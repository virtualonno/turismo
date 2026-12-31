#include "video.h"
#include "../gtmain_internal.h"

void clear_ots(int target)
{
    DispState *v = &g_gtmain_disp_state;
    int i;

    switch (target) {
    case CLEAR_OT_FRONT:
        ot_clear_pool(v->front);
        break;
    case CLEAR_OT_BACK:
        ot_clear_pool(v->back);
        break;
    case CLEAR_OT_BOTH:
        for (i = 0; i < 2; i++) {
            ot_clear_pool(i);
        }
        break;
    }
}
