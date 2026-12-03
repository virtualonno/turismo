#include <sys/types.h>
#include <libcd.h>
#include "boot_internal.h"
/* Issues a CD-ROM command without waiting, remembering it and its parameter. */

extern int g_boot_cd_param;
extern unsigned char g_boot_cd_com;

void cd_issue_cmd(int com, int param)
{
    g_boot_cd_com = com;
    g_boot_cd_param = param;
    CdControlF(com & 0xff, param);
}

/* CD sync callback while idle: keeps the interrupt and result, and resets
   the disc state when the result shows the shell open. */


int cd_idle_sync_cb(unsigned char intr, int *result)
{
    int status;

    g_boot_cd_intr_status = intr;
    status = *result;
    g_boot_cd_result = status;
    status &= 0x10;
    if (status != 0) {
        status = cd_reset_disc_state();
    }
    return status;
}
