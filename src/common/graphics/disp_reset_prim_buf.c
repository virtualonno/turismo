#include "gt_config.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include "graphics/disp_state.h"

#if GT_PROG_GTEND
#define DISPLAY_STATE g_gtend_disp
#define PRIM_BUF_SELECT prim_buf_select
void prim_buf_select(int idx);
#else
#define DISPLAY_STATE g_boot_disp
#define PRIM_BUF_SELECT prim_buf_reset
void prim_buf_reset(int idx);
#endif

/* Restart the primitive buffer belonging to the front or back display buffer. */
void disp_reset_prim_buf(int back)
{
    DispState *ds = &DISPLAY_STATE;
    int idx;

    if (back == 0) {
        idx = ds->front;
    } else {
        idx = ds->back;
    }
    PRIM_BUF_SELECT(idx);
}

/* A flip can wait for no blanks, the next blank, or a specified count. */
void disp_wait_vsync(void)
{
    DispState *ds = &DISPLAY_STATE;
    int mode = ds->vsync;

    if (mode == 0) {
        return;
    }
    if (mode == 1) {
        VSync(0);
    } else {
        VSync(ds->vsync);
    }
}
