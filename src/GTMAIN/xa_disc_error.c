#include "xa_stream.h"
#include "gtmain_internal.h"

int cd_reset_disc_state(void);

void xa_handle_disc_error(u_char intr, int flags)
{
    if (intr != CdlDiskError) {
        return;
    }
    if (flags & CdlStatShellOpen) {
        cd_reset_disc_state();
        xa_restore_cd_callbacks();
    } else if (flags & CdlStatError) {
        if (g_gtmain_cd_active_cmd_state == XA_WAIT_GETLOC) {
            g_gtmain_cd_active_cmd_state = XA_READING;
        } else {
            xa_pause_for_stop();
        }
    }
}
