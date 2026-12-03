#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "disp_state.h"
#include "gtmenu_internal.h"

/* Draws the ordering table of the front or the back display buffer. */


extern DispState g_disp_state;

void disp_draw_ot(int back)
{
    DispState *disp = &g_disp_state;
    int buf;

    if (back == 0) {
        buf = disp->front;
    } else {
        buf = disp->back;
    }
    gtmenu_ot_draw(buf);
}

/* Flips the display buffers. mode 1 waits for vertical blank first, mode 2
   for drawing to finish and then vertical blank. */

enum {
    DISP_SWAP_WAIT_VSYNC = 1,
    DISP_SWAP_WAIT_DRAW_AND_VSYNC = 2
};

void disp_swap_buffers(int mode)
{
    DispState *disp = &g_disp_state;
    int back = disp->back;
    int front = disp->front;

    disp->front = back;
    disp->back = front;
    switch (mode) {
    case DISP_SWAP_WAIT_DRAW_AND_VSYNC:
        DrawSync(0);
        /* fall through */
    case DISP_SWAP_WAIT_VSYNC:
        disp_wait_vsync();
    }
    disp_apply_envs();
    if (disp->disp_mask == 0) {
        disp_set_mask(1);
    }
}

extern int g_gtmenu_disp_mask_state;

void disp_set_mask(int on)
{
    g_gtmenu_disp_mask_state = on;
    SetDispMask(on != 0);
}
