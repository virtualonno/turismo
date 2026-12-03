#include <sys/types.h>
#include <libgte.h>
#include <libetc.h>
#include <libgpu.h>
#include "disp_state.h"
#include "ot_pool.h"
#include "gtmenu_internal.h"

void gtmenu_ot_draw(int buf_idx)
{
    u_long *ot;

    ot = gtmenu_ot_last_tag(buf_idx);
    DrawOTag(ot);
}

extern DispState g_disp_state;

/* Wait out a flip as the display state asks: not at all, one VSync(0), or VSync(vsync). */
void disp_wait_vsync(void)
{
    DispState *disp = &g_disp_state;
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
