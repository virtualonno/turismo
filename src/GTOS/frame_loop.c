#include <sys/types.h>
#include <libgte.h>
#include <libetc.h>
#include <libgpu.h>
#include "callback.h"
#include "display.h"
#include "frame_loop.h"
#include "ordering_table.h"
#include "video_mode_info.h"
#include "gtos_internal.h"

extern VideoModeInfo k_gtos_video_mode_presets[];

void disp_init_mode(int flags)
{
    int mode = flags & 7;
    DispState *p = &g_disp_state;
    VideoModeInfo *info = &k_gtos_video_mode_presets[mode];
    int i;
    int mode_flag;

    p->mode = mode;
    mode_flag = info->flag;
    p->rect[0].x = 0;
    p->rect[0].y = 0;
    p->flag = mode_flag;
    p->rect[0].w = info->w;
    p->rect[0].h = info->h;
    p->rect[1].x = info->x2;
    p->rect[1].y = info->y2;
    p->rect[1].w = info->w;
    p->rect[1].h = info->h;
    if (flags & 0x20)
        SetVideoMode(1);

    for (i = 0; i < 2; i++) {
        SetDefDispEnv(&p->disp[i], p->rect[i].x, p->rect[i].y,
                      p->rect[i].w, p->rect[i].h);
        SetDefDrawEnv(&p->draw[i], p->rect[i].x, p->rect[i].y,
                      p->rect[i].w, p->rect[i].h);
        if (flags & 0x10)
            p->disp[i].isrgb24 = 1;
        if (flags & 8)
            p->disp[i].isinter = 1;
        if (flags & 0x20) {
#if defined(VERSION_US) || defined(VERSION_EU)
            if (mode == 7 || mode == 37)
#else
            if (mode == 6)
#endif
                p->disp[i].screen.y = 16;
            else
                p->disp[i].screen.y = 24;
        }
    }
    if (!(flags & 0x40)) {
        p->front = 0;
        p->back = 1;
    }
    p->vsync = 1;
}

/* Display: sets the vertical blanks a flip waits. */

void disp_set_vsync(int vsync)
{
    g_disp_state.vsync = vsync;
}

void disp_set_bg_color(unsigned char isbg, unsigned char r, unsigned char g, unsigned char b)
{
    DispState *ds = &g_disp_state;
    int i;

    for (i = 0; i < 2; i++) {
        ds->draw[i].isbg = isbg;
        ds->draw[i].r0 = r;
        ds->draw[i].g0 = g;
        ds->draw[i].b0 = b;
    }
}

/* Ordering-table pool: links a node in by priority if its slice still fits, then lays the pool out again. */

extern struct OtPool g_ot_pool_state;

int ot_pool_insert(struct OtNode *node)
{
    int inserted;
    struct OtNode *prev;
    unsigned int used;
    int len;
    struct OtNode *next;
    int prio;

    /* pointer walk keeps used and limit addressed off one base register */
    unsigned char *counter = (unsigned char *)&g_ot_pool_state.used;
    unsigned int total = *(unsigned int *)counter + node->len;

    counter += 4;
    if (*(unsigned int *)counter < total) {
        inserted = 0;
    } else {
        unsigned char *field;

        prev = 0;
        field = (unsigned char *)&g_ot_pool_state.used;
        used = *(unsigned int *)field;
        len = node->len;
        *(unsigned int *)field = used + len;
        field -= 12;
        next = *(struct OtNode **)field;
        if (next != 0) {
            prio = node->prio;
            do {
                struct OtNode *after;
                if (prio < next->prio) {
                    break;
                }
                after = next->next;
                prev = next;
                next = after;
            } while (next != 0);
        }
        if (prev == 0) {
            g_ot_pool_state.head = node;
        } else {
            prev->next = node;
        }
        if (next != 0) {
            next->prev = node;
        }
        node->prev = prev;
        node->next = next;
        ot_pool_layout();
        inserted = 1;
    }
    return inserted;
}

void frame_loop_nop_cb(void)
{
}

int frame_loop_vsync_cb(void)
{
    int total_vsyncs;
    int v2;

    total_vsyncs = g_gtos_frame_total_vsyncs;
    v2 = g_gtos_frame_vsync_cb;
    g_gtos_frame_total_vsyncs = total_vsyncs + 1;
    g_gtos_frame_vsync_count += 1;
    return ((int (*)())v2)();
}

/* The frame loop: runs a FrameLoop's callbacks once per frame, paced by the vertical blank,
   until its is_done returns nonzero. */

extern FrameLoop *g_gtos_frame_loop_desc;
#ifdef VERSION_WEST
void frame_loop_nop_cb(void);
#else
#endif
void vsync_cb_register(CbNode *node);

int frame_loop_exec(FrameLoop *loop)
{
    int *vsyncs;
    int (*vsync)(void);
    DispState *ds;
    CbNode node;
    int vsync_wait;
    int result;

    vsyncs = &g_gtos_frame_total_vsyncs;
    vsync = loop->vsync;
    ds = &g_disp_state;
    g_gtos_frame_loop_desc = loop;
    g_gtos_frame_vsync_count = 0;
    if (vsync == 0) {
#ifdef VERSION_WEST
        vsync = (int (*)(void))frame_loop_nop_cb;
#else
        vsync = (int (*)(void))frame_loop_nop_cb;
#endif
    }
    g_gtos_frame_vsync_cb = (int)vsync;
    *vsyncs = 0;
    node.fn = (void (*)(void))frame_loop_vsync_cb;
    node.prio = 0;
    vsync_cb_register(&node);
    VSync(0);
    disp_reset_graph();
    for (;;) {
        if (loop->begin != 0) {
            loop->begin();
        }
        if (loop->no_ot == 0) {
            disp_begin_frame(DISP_FRONT);
        }
        if (loop->update != 0) {
            loop->update();
        }
        if (loop->is_done != 0 && (result = loop->is_done()) != 0) {
            break;
        }
        if (loop->draw != 0) {
            loop->draw(0);
        }
        if (loop->reset_gpu == 0) {
            DrawSync(0);
        }
        if (loop->after_draw != 0) {
            loop->after_draw();
        }
        vsync_wait = ds->vsync;
        while (*(volatile int *)vsyncs < vsync_wait) {
        }
        if (loop->wait_vsync != 0) {
            *vsyncs = 0;
            /* kept: a while loop's exit test is copied below the body (jump.c duplicate_loop_exit_test); this test is not */
            for (;;) {
                if (*vsyncs == 0) {
                    if (loop->idle != 0) {
                        loop->idle();
                    }
                    continue;
                }
                break;
            }
        }
        *vsyncs = 0;
        if (loop->reset_gpu != 0) {
            ResetGraph(1);
        }
        if (loop->before_swap != 0) {
            loop->before_swap();
        }
        disp_swap_buffers(0);
        if (loop->after_swap != 0) {
            loop->after_swap();
        }
        if (loop->no_ot == 0) {
            disp_draw_ot(DISP_BACK);
        }
    }
    DrawSync(0);
    vsync_cb_unregister(&node);
    return result;
}

/* Display: shows or masks the display and records the requested state. */

void disp_set_mask(int on)
{
    g_disp_state.disp_mask = on;
    SetDispMask(on != 0);
}
