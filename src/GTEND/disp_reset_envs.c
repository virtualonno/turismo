#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gtend_internal.h"

void disp_reset_envs(void)
{
    ResetGraph(1);
    disp_apply_envs();
}

void disp_begin_frame(int target_buf)
{
    disp_clear_ot(target_buf);
    disp_reset_prim_buf(target_buf);
}

struct EndState {
    unsigned char leading[248];
    int buffer;
    int otherBuffer;
    int flag;
};
void disp_set_mask(int on);
void disp_apply_envs(void);
void disp_wait_vsync(void);

enum {
    GTEND_DISP_SWAP_VSYNC = 1,
    GTEND_DISP_SWAP_DRAW_AND_VSYNC = 2
};

void disp_swap_buffers(int mode)
{
    struct EndState *state = (struct EndState *)g_gtend_disp;
    int other = state->otherBuffer;
    int current = state->buffer;

    state->buffer = other;
    state->otherBuffer = current;
    switch (mode) {
    case GTEND_DISP_SWAP_DRAW_AND_VSYNC:
        DrawSync(0);
        /* fall through */
    case GTEND_DISP_SWAP_VSYNC:
        disp_wait_vsync();
        break;
    }
    disp_apply_envs();
    if (state->flag == 0)
        disp_set_mask(1);
}
