/* Clears the ordering tables of the front (0) or back (1) display buffer, or both (2). */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "disp_state.h"
#include "gtend_internal.h"

enum {
    GTEND_OT_BUF_FRONT = 0,
    GTEND_OT_BUF_BACK = 1,
    GTEND_OT_BUF_BOTH = 2
};

void disp_clear_ot(int which)
{
    DispState *ds = &g_gtend_disp;
    int i;

    switch (which) {
    case GTEND_OT_BUF_FRONT:
        ot_pool_clear(ds->front);
        break;
    case GTEND_OT_BUF_BACK:
        ot_pool_clear(ds->back);
        break;
    case GTEND_OT_BUF_BOTH:
        for (i = 0; i < 2; i++) {
            ot_pool_clear(i);
        }
        break;
    }
}
