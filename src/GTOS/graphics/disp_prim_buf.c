#include <sys/types.h>
#include <libgte.h>
#include <libetc.h>
#include <libgpu.h>
#include "display.h"
#include "../gtos_internal.h"
#include "graphics/ordering_table.h"

/* Display: points primitive allocation at the front or back buffer's area. */

void disp_select_prim_buf(int which)
{
    DispState *ds = &g_disp_state;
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
    DispState *ds = &g_disp_state;
    int n = ds->vsync;

    if (n != 0) {
        if (n == 1) {
            VSync(0);
        } else {
            VSync(ds->vsync);
        }
    }
}

void ot_pool_draw_buf(int pool_index)
{
    u_long *ot;

    ot = ot_pool_tail(pool_index);
    DrawOTag(ot);
}
