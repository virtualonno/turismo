#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "disp_state.h"
#include "gtend_internal.h"

/* Puts the front (back 0) or back buffer's drawing environment. */

extern DispState g_gtend_disp;

void disp_put_draw_env(int use_back)
{
    DispState *ds = &g_gtend_disp;
    int idx = (use_back == 0) ? ds->front : ds->back;

    PutDrawEnv(&ds->draw[idx]);
}

/* Sets up the primitive pool over two ordering tables and clears both. */

enum {
    GTEND_OT_INIT_CLEAR_BOTH = 2
};

void ot_pool_init(unsigned long *ot0, unsigned long *ot1, unsigned int limit)
{
    ot_pool_setup(ot0, ot1, limit);
    disp_clear_ot(GTEND_OT_INIT_CLEAR_BOTH);
}

/* GPU packet buffers: set the two frame buffers' packet areas and their size. */

void prim_buf_init(int buf0, int buf1, int size)
{
    /* post-increment pointer keeps both buffer stores on one base register */
    int *p = g_gtend_gpu_pkt_bufs_buf;

    *p++ = buf0;
    *p = buf1;
    g_gtend_gpu_pkt_buf_size = size;
}

/* Sets up both display buffers for a video mode: flags & 7 picks the row,
   0x08 interlace, 0x10 24-bit colour, 0x20 PAL, 0x40 keeps front and back. */
#include <libetc.h>

#include "video_mode_info.h"
extern VideoModeInfo k_gtend_display_mode_table[];

void disp_set_mode(int flags)
{
    int mode = flags & 7;
    DispState *ds = &g_gtend_disp;
    VideoModeInfo *m = &k_gtend_display_mode_table[mode];
    int i;
    int mode_flag;

    ds->mode = mode;
    mode_flag = m->flag;
    ds->rect[0].x = 0;
    ds->rect[0].y = 0;
    ds->flag = mode_flag;
    ds->rect[0].w = m->w;
    ds->rect[0].h = m->h;
    ds->rect[1].x = m->x2;
    ds->rect[1].y = m->y2;
    ds->rect[1].w = m->w;
    ds->rect[1].h = m->h;
    if (flags & 0x20) {
        SetVideoMode(1);
    }
    for (i = 0; i < 2; i++) {
        SetDefDispEnv(&ds->disp[i], ds->rect[i].x, ds->rect[i].y, ds->rect[i].w, ds->rect[i].h);
        SetDefDrawEnv(&ds->draw[i], ds->rect[i].x, ds->rect[i].y, ds->rect[i].w, ds->rect[i].h);
        if (flags & 0x10) {
            ds->disp[i].isrgb24 = 1;
        }
        if (flags & 8) {
            ds->disp[i].isinter = 1;
        }
        if (flags & 0x20) {
#if defined(VERSION_US) || defined(VERSION_EU)
            if (mode == 7 || mode == 37) {
#else
            if (mode == 6) {
#endif
                ds->disp[i].screen.y = 16;
            } else {
                ds->disp[i].screen.y = 24;
            }
        }
    }
    if ((flags & 0x40) == 0) {
        ds->front = 0;
        ds->back = 1;
    }
    ds->vsync = 1;
}
