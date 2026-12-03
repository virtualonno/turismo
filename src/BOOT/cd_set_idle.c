#include <sys/types.h>
#include <libcd.h>
#include "boot_internal.h"


int cd_set_idle(void)
{
    CdSyncCallback((int)cd_idle_sync_cb);
    CdReadyCallback(0);
    *(char *)&g_boot_cd_io_state = 0;
    return 0;
}

void cd_pause(void)
{
    CdReadyCallback(0);
    CdControlF(9, 0);
}

/* CD: answers a disc-error interrupt, idling the drive if the lid is open, else stopping it. */


int cd_handle_error_boot(int intr, int status)
{
    int ret;

    if (intr == 5) {
        if ((status & 0x10) != 0) {
            g_boot_cd_err_code = 4;
            cd_reset_disc_state();
            ret = cd_set_idle();
        } else {
            g_boot_cd_err_code = 2;
            ret = cd_pause_to_stop_boot();
        }
    } else {
        ret = 5;
    }
    return ret;
}

int cd_seek_sector_boot(void)
{
    int lba;
    int v2;
    int cd_loc;

    lba = g_boot_cd_lba;
    *(char *)&g_boot_cd_err_code = 0;
    v2 = CdIntToPos(lba, (int)&cd_loc);
    CdControlF(2, v2);
    *(char *)&g_boot_cd_io_state = 3;
    return 3;
}


int cd_pause_to_stop_boot(void)
{
    cd_pause();
    *(char *)&g_boot_cd_io_state = 1;
    return 1;
}


int cd_pause_to_seek_boot(void)
{
    cd_pause();
    *(char *)&g_boot_cd_io_state = 2;
    return 2;
}
