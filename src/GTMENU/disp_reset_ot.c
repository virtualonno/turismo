#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "ot_pool.h"

#include "disp_state.h"
#include "gtmenu_internal.h"

void disp_reset_ot(int target_buf)
{
    DispState *v = &g_gtmenu_disp_state;
    int i;

    switch (target_buf) {
    case DISP_OT_FRONT:
        gtmenu_ot_reset(v->front);
        break;
    case DISP_OT_BACK:
        gtmenu_ot_reset(v->back);
        break;
    case DISP_OT_BOTH:
        for (i = 0; i < 2; i++) {
            gtmenu_ot_reset(i);
        }
        break;
    }
}
