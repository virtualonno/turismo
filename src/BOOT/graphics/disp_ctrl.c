#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "graphics/disp_state.h"
#include "../boot_internal.h"
#include "graphics/ordering_table.h"
#include <libetc.h>
#include "../frame_loop.h"
#include "../vsync_hook.h"

void disp_set_vsync(int vsync_mode)
{
    g_boot_disp.vsync = vsync_mode;
}

/* Sets both draw environments' background clear flag and colour. */

void disp_set_bg_color(unsigned char isbg, unsigned char r, unsigned char g, unsigned char b)
{
    DispState *disp = &g_boot_disp;
    int i;

    for (i = 0; i < 2; i++) {
        disp->draw[i].isbg = isbg;
        disp->draw[i].r0 = r;
        disp->draw[i].g0 = g;
        disp->draw[i].b0 = b;
    }
}

int boot_ot_insert(struct OtNode *node)
{
    struct OtNode *prev;
    struct OtNode *cur;

    if (g_boot_ot_pool_state.used + node->len > g_boot_ot_pool_state.limit) {
        return 0;
    }
    g_boot_ot_pool_state.used += node->len;
    prev = 0;
    cur = g_boot_ot_pool_state.head;
    if (cur != 0) {
        int prio = node->prio;
        do {
            struct OtNode *next;
            if (prio < cur->prio) {
                break;
            }
            next = cur->next;
            prev = cur;
            cur = next;
        } while (cur != 0);
    }
    if (prev == 0) {
        g_boot_ot_pool_state.head = node;
    } else {
        prev->next = node;
    }
    if (cur != 0) {
        cur->prev = node;
    }
    node->prev = prev;
    node->next = cur;
    ot_pool_layout();
    return 1;
}

static void frame_loop_noop(void)
{
}

/* The frame loop's VSync hook: counts vblanks and calls the running loop's vblank callback. */

void frame_loop_vsync_cb(void)
{
    g_boot_frame_vsync_wait++;
    g_boot_frame_vblank_count++;
    g_boot_frame_vblank_cb();
}

/* The boot frame loop: runs a FrameLoop's callbacks once per frame, double-buffered,
   paced by a VSync hook that counts vblanks. */

int boot_frame_loop_run(FrameLoop *loop)
{
    volatile int *vblanks;
    void (*vblank)(void);
    DispState *disp;
    struct VSyncNode hook;
    void (*frame_start)(void);
    void (*update)(void);
    int done;
    int (*is_done)(void);
    void (*draw)();
    void (*draw_end)(void);
    int vsync;
    void (*vblank_idle)(void);
    void (*before_swap)(void);
    void (*after_swap)(void);

    vblanks = &g_boot_frame_vsync_wait;
    vblank = loop->vblank;
    disp = &g_boot_disp;
    g_boot_frame_loop = loop;
    g_boot_frame_vblank_count = 0;
    if (vblank == 0) {
        vblank = frame_loop_noop;
    }
    g_boot_frame_vblank_cb = vblank;
    *vblanks = 0;
    hook.fn = frame_loop_vsync_cb;
    hook.prio = 0;
    vsync_add_hook(&hook);
    VSync(0);
    disp_reset_graph();
    for (;;) {
        frame_start = loop->frame_start;
        if (frame_start != 0) {
            frame_start();
        }
        if (loop->no_ot == 0) {
            disp_begin_frame(0);
        }
        update = loop->update;
        if (update != 0) {
            update();
        }
        is_done = loop->is_done;
        if (is_done != 0) {
            done = is_done();
            if (done != 0) {
                break;
            }
        }
        draw = loop->draw;
        if (draw != 0) {
            draw(0);
        }
        if (loop->reset_gpu == 0) {
            DrawSync(0);
        }
        draw_end = loop->draw_end;
        if (draw_end != 0) {
            draw_end();
        }
        vsync = disp->vsync;
        while (*vblanks < vsync) {
        }
        if (loop->wait_vblank != 0) {
            *vblanks = 0;
            while (*vblanks == 0) {
                vblank_idle = loop->vblank_idle;
                if (vblank_idle != 0) {
                    vblank_idle();
                }
            }
        }
        *vblanks = 0;
        if (loop->reset_gpu != 0) {
            ResetGraph(1);
        }
        before_swap = loop->before_swap;
        if (before_swap != 0) {
            before_swap();
        }
        disp_swap_buffers(0);
        after_swap = loop->after_swap;
        if (after_swap != 0) {
            after_swap();
        }
        if (loop->no_ot == 0) {
            disp_draw_ot(1);
        }
    }
    DrawSync(0);
    vsync_remove_hook(&hook);
    return done;
}

unsigned int g_boot_pad_mgr_state[25];
int g_boot_session_vsync_ticks;
int g_boot_global_vsync_ticks;
