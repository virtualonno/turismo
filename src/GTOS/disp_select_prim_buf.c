#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include "display.h"
#include "gtos_internal.h"
/* Display: points primitive allocation at the front or back buffer's area. */


void disp_select_prim_buf(int which)
{
    DispState *ds = &g_gtos_disp_state;
    int index;

    if (which == DISP_FRONT)
        index = ds->front;
    else
        index = ds->back;
    prim_buf_select(index);
}

/* Display: waits the vertical blanks a flip asks for. */

void disp_wait_vsync(void)
{
    DispState *ds = &g_gtos_disp_state;
    int n = ds->vsync;

    if (n != 0) {
        if (n == 1) {
            VSync(0);
        } else {
            VSync(ds->vsync);
        }
    }
}
