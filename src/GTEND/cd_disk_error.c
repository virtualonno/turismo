#include <sys/types.h>
#include <libcd.h>
#include "gtend_internal.h"


void cd_disk_error(unsigned char intr, int status)
{
    if (intr != CdlDiskError) {
        return;
    }
    if (status & CdlStatShellOpen) {
        cd_on_shell_open();
        xa_finish_idle();
    } else if (status & CdlStatError) {
        if (g_gtend_cd_cmd_state == 15) {
            g_gtend_cd_cmd_state = 16;
        } else {
            xa_pause_to_idle();
        }
    }
}
