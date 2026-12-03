#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include "disp_state.h"
#include "boot_internal.h"
/* Restarts the primitive buffer of the display state's front or back buffer. */


extern DispState g_boot_disp;

void disp_reset_prim_buf(int back)
{
    DispState *disp = &g_boot_disp;
    int idx;

    if (back == 0) {
        idx = disp->front;
    } else {
        idx = disp->back;
    }
    prim_buf_reset(idx);
}

/* Waits for the vertical blank a flip asks for: none, the next one, or the count in vsync. */



void disp_wait_vsync(void)
{
    DispState *disp = &g_boot_disp;
    int mode = disp->vsync;

    if (mode == 0) {
        return;
    }
    if (mode == 1) {
        VSync(0);
    } else {
        VSync(disp->vsync);
    }
}
