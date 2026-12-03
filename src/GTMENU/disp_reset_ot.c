#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "ot_pool.h"
#include "disp_state.h"
#include "gtmenu_internal.h"

extern DispState g_disp_state;

void disp_reset_ot(int target_buf)
{
    DispState *v = &g_disp_state;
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

void gtmenu_ot_init(u_long *ot0, u_long *ot1, unsigned int limit)
{
    gtmenu_ot_set_buffers(ot0, ot1, limit);
    disp_reset_ot(DISP_OT_BOTH);
}
