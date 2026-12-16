#include "gtos_internal.h"
#include "xa_stream_control.h"
/* Sets where a CD read copies to and how many bytes (rounded up to words); returns the sectors that takes. */

int cd_read_set_target(char *dst, int size)
{
    int bytes;

    bytes = (size + 3) & ~3;
    g_gtos_cd_read_rem_bytes = bytes;
    g_gtos_cd_read_dst_ptr = dst;
    return (unsigned int)(bytes + 0x7ff) >> 11;
}

/* The CD sync callback of an idle drive: keeps the interrupt and status, and restarts the disc check when the shell is open. */
extern unsigned char g_gtos_cd_last_intr_alias;
extern int g_gtos_eu_cd_last_status;

void cd_idle_sync_cb(unsigned char intr, int *result)
{
    int status;

    g_gtos_cd_last_intr_alias = intr;
    status = *result;
    g_gtos_eu_cd_last_status = status;
    if ((status & 0x10) != 0) {
        disc_check_reset();
    }
}
