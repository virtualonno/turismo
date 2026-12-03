/* Called when the CD shell opens: the disc must be probed again. */
#include "gtend_internal.h"

enum {
    GTEND_SHELL_PROBE_WAIT_MOTOR = 1
};

int dir_lookup_reset();

int cd_on_shell_open(void)
{
    g_gtend_cd_error_code = 4;
    g_gtend_cd_mode_param = 0;
    g_gtend_cd_probe_phase = GTEND_SHELL_PROBE_WAIT_MOTOR;
    g_gtend_cd_disc_type = 0;
    return dir_lookup_reset();
}
