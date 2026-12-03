#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "disp_state.h"
#include "gtend_internal.h"

extern DispState g_gtend_disp;

void disp_draw_ot(int back)
{
    DispState *state = &g_gtend_disp;
    int value;

    if (!back)
        value = state->front;
    else
        value = state->back;
    ot_pool_draw(value);
}

void disp_reset_envs(void)
{
    ResetGraph(1);
    disp_apply_envs();
}

void disp_begin_frame(int buf_sel)
{
    disp_clear_ot(buf_sel);
    disp_reset_prim_buf(buf_sel);
}

void disp_set_mask(int on);
void disp_apply_envs(void);
void disp_wait_vsync(void);

enum {
    GTEND_DISP_SWAP_VSYNC = 1,
    GTEND_DISP_SWAP_DRAW_AND_VSYNC = 2
};

void disp_swap_buffers(int wait)
{
    DispState *state = &g_gtend_disp;
    int other = state->back;
    int current = state->front;

    state->front = other;
    state->back = current;
    switch (wait) {
    case GTEND_DISP_SWAP_DRAW_AND_VSYNC:
        DrawSync(0);
        /* fall through */
    case GTEND_DISP_SWAP_VSYNC:
        disp_wait_vsync();
        break;
    }
    disp_apply_envs();
    if (state->disp_mask == 0)
        disp_set_mask(1);
}
