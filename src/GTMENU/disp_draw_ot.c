/* Draws the ordering table of the front or the back display buffer. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "disp_state.h"
#include "gtmenu_internal.h"


void disp_draw_ot(int back)
{
    DispState *disp = &g_gtmenu_disp_state;
    int buf;

    if (back == 0) {
        buf = disp->front;
    } else {
        buf = disp->back;
    }
    gtmenu_ot_draw(buf);
}
