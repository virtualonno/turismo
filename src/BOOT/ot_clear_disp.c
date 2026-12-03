#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "disp_state.h"
#include "boot_internal.h"

extern DispState g_boot_disp;

enum {
    BOOT_OT_BUF_FRONT = 0,
    BOOT_OT_BUF_BACK = 1,
    BOOT_OT_BUF_BOTH = 2
};

void ot_clear_disp(int buffer_select)
{
    DispState *v = &g_boot_disp;
    int i;

    switch (buffer_select) {
    case BOOT_OT_BUF_FRONT:
        ot_pool_clear(v->front);
        break;
    case BOOT_OT_BUF_BACK:
        ot_pool_clear(v->back);
        break;
    case BOOT_OT_BUF_BOTH:
        for (i = 0; i < 2; i++) {
            ot_pool_clear(i);
        }
        break;
    }
}
