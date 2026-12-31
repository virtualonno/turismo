#include "../boot_internal.h"

enum {
    BOOT_CD_INIT_WAIT_MOTOR = 1
};

void cd_reset_disc_state(void)
{
    g_boot_cd_err_code = 4;
    *(char *)&g_boot_cd_setmode_param = 0;
    g_boot_cd_init_phase = BOOT_CD_INIT_WAIT_MOTOR;
    g_boot_cd_disc_type = 0;
    iso_dir_reset();
}
