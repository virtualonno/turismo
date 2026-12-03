#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "disp_state.h"
#include "gtend_internal.h"

/* Clears the ordering tables of the front (0) or back (1) display buffer, or both (2). */

extern DispState g_gtend_disp;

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

/* Called when the CD shell opens: the disc must be probed again. */

enum {
    GTEND_SHELL_PROBE_WAIT_MOTOR = 1
};

int cd_on_shell_open(void)
{
    g_gtend_cd_error_code = 4;
    g_gtend_cd_mode_param[0] = 0;
    g_gtend_cd_probe_phase = GTEND_SHELL_PROBE_WAIT_MOTOR;
    g_gtend_cd_disc_type = 0;
    dir_lookup_reset();
}
