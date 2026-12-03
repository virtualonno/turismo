#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "video.h"
#include "gtmain_internal.h"

/* Frame setup: reset the GPU and load the front display and back drawing environments. */

void video_reset_alias(void)
{
    ResetGraph(1);
    video_apply_envs();
}

/* Frame flip: exchange the front and back buffers, wait as WAIT asks, show the new front. */

extern int g_gtmain_back_buffer_idx, g_gtmain_front_buffer_idx;

void video_flip_alias(int wait)
{
    int front;
    int back;
    DispState *v;

    front = g_gtmain_front_buffer_idx;
    back = g_gtmain_back_buffer_idx;
    v = &g_gtmain_disp_state;
    g_gtmain_back_buffer_idx = front;
    g_gtmain_front_buffer_idx = back;
    if (wait != 1) {
        if (wait == 2) {
            DrawSync(0);
            video_wait_vsync();
        }
    } else {
        video_wait_vsync();
    }
    video_apply_envs();
    if (v->disp_mask == 0) {
        video_set_disp_mask(1);
    }
}

/* Frame drawing: draw the ordering table of the front (0) or back (nonzero) buffer. */

void video_draw_ot_alias(int buf)
{
    DispState *v = &g_gtmain_disp_state;
    int idx;

    if (buf == 0) {
        idx = v->front;
    } else {
        idx = v->back;
    }
    ot_draw(idx);
}
