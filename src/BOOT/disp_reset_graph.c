#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "boot_internal.h"
#include "disp_state.h"

void disp_reset_graph(void)
{
    ResetGraph(1);
    disp_apply_envs();
}

void disp_begin_frame(int buf_sel)
{
    ot_clear_disp(buf_sel);
    disp_reset_prim_buf(buf_sel);
}

/* Exchanges the front and back buffers and puts their environments; wait 1 waits for
   the vsync, 2 also for drawing to end first. */


extern DispState g_boot_disp;

enum {
    BOOT_DISP_SWAP_VSYNC = 1,
    BOOT_DISP_SWAP_DRAW_AND_VSYNC = 2
};

void disp_swap_buffers(int wait)
{
    DispState *disp = &g_boot_disp;
    int back = disp->back;
    int front = disp->front;

    disp->front = back;
    disp->back = front;
    switch (wait) {
    case BOOT_DISP_SWAP_DRAW_AND_VSYNC:
        DrawSync(0);
        /* fall through */
    case BOOT_DISP_SWAP_VSYNC:
        disp_wait_vsync();
    }
    disp_apply_envs();
    if (disp->disp_mask == 0) {
        disp_set_mask(1);
    }
}
