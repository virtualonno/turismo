#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "display.h"
#include "gtos_internal.h"
/* Display: resets the GPU and puts both buffers' environments. */


void disp_reset_graph(void)
{
    ResetGraph(1);
    disp_apply_envs();
}

/* Display: starts a frame in the front or back buffer by clearing its
   ordering table. */

void disp_begin_frame(int which)
{
    disp_clear_ot(which);
    disp_select_prim_buf(which);
}

/* Display: swaps the front and back buffers, optionally waiting first, and
   shows the display if it is still masked. */

/* What a flip waits for before putting the new environments. */
#define FLIP_WAIT_VSYNC 1
#define FLIP_WAIT_DRAW 2


void disp_swap_buffers(int wait)
{
    DispState *ds = &g_gtos_disp_state;
    int back = ds->back;
    int front = ds->front;

    ds->front = back;
    ds->back = front;
    switch (wait) {
    case FLIP_WAIT_DRAW:
        DrawSync(0);
        /* fall through */
    case FLIP_WAIT_VSYNC:
        disp_wait_vsync();
        break;
    }
    disp_apply_envs();
    if (ds->disp_mask == 0) {
        disp_set_mask(1);
    }
}
