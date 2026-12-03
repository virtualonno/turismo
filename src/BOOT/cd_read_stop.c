#include <sys/types.h>
#include <libapi.h>
#include "boot_internal.h"

enum {
    BOOT_CD_STOP_STATE_IDLE = 0,
    BOOT_CD_STOP_STATE_READING = 6
};

enum {
    BOOT_CD_STOP_REQ_NONE = 0,
    BOOT_CD_STOP_REQ_STOP = 2
};

static void cd_read_stop(void)
{
    unsigned char state;
    int pending;

    EnterCriticalSection();
    state = *(unsigned char *)&g_boot_cd_io_state;
    if (cd_state_can_read_boot(state) != 0) {
        pending = BOOT_CD_STOP_REQ_STOP;
        if (state == BOOT_CD_STOP_STATE_IDLE) {
            pending = BOOT_CD_STOP_REQ_NONE;
        } else if (state == BOOT_CD_STOP_STATE_READING) {
            cd_pause_to_stop_boot();
            pending = BOOT_CD_STOP_REQ_NONE;
        }
        g_boot_cd_pending_cmd = pending;
    }
    ExitCriticalSection();
}

/* Sets the destination and word-rounded length of the next read; returns its
   length in 2048-byte sectors. */

int cd_set_read_buf(char *buf, int len)
{
    int size;

    size = len + 3 & -4;
    g_boot_cd_read_rem = size;
    g_boot_cd_read_dst = buf;
    return (unsigned int)(size + 0x7ff) >> 0xb;
}
