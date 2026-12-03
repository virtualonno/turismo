#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include "disp_state.h"
#include "gtend_internal.h"
/* Select the primitive buffer belonging to the front (0) or back display buffer. */

extern DispState g_gtend_disp;

void disp_reset_prim_buf(int back)
{
    DispState *ds = &g_gtend_disp;
    int value;

    if (back == 0)
        value = ds->front;
    else
        value = ds->back;
    prim_buf_select(value);
}

void disp_wait_vsync(void)
{
    DispState *ds = &g_gtend_disp;
    int m = ds->vsync;

    if (m != 0) {
        if (m == 1) {
            VSync(0);
        } else {
            VSync(ds->vsync);
        }
    }
}
