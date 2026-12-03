#include <sys/types.h>
#include <libapi.h>
#include "gtend_internal.h"

enum {
    GTEND_CD_ABORT_STATE_IDLE = 0,
    GTEND_CD_ABORT_STATE_READING = 6
};

enum {
    GTEND_CD_ABORT_REQ_NONE = 0,
    GTEND_CD_ABORT_REQ_STOP = 2
};

static void cd_read_abort(void)
{
    unsigned char state;
    int value;

    EnterCriticalSection();
    state = *(unsigned char *)&g_gtend_cd_cmd_state;
    if (cd_read_can_start(state) != 0) {
        value = GTEND_CD_ABORT_REQ_STOP;
        if (state == GTEND_CD_ABORT_STATE_IDLE) {
            value = GTEND_CD_ABORT_REQ_NONE;
        } else if (state == GTEND_CD_ABORT_STATE_READING) {
            cd_read_stop_to_idle();
            value = GTEND_CD_ABORT_REQ_NONE;
        }
        g_gtend_cd_pending_req = value;
    }
    ExitCriticalSection();
}


int cd_read_set_sector_cb(int callback)
{
    int prev_cb;
    int v2;

    prev_cb = g_gtend_cd_sector_callback;
    if (callback == 0) {
        v2 = (int)cd_read_default_sector_cb;
    } else {
        v2 = callback;
    }
    g_gtend_cd_sector_callback = v2;
    return prev_cb;
}

/* Start reading `size` bytes from sector `lba` into `dst` without waiting. */

int cd_read_set_buffer(char *dst, int size);

void cd_read_async(int dst, int lba, int size)
{
    cd_read_set_buffer(dst, size);
    cd_read_start(lba);
}


int cd_read_wait(void)
{
    do {
    } while (cd_is_idle() == 0);
    return *(unsigned char *)&g_gtend_cd_error_code;
}

/* Sets where the next CD read stores its data and how many bytes it takes;
   returns the length in 2048-byte sectors. */


int cd_read_set_buffer(char *dst, int size)
{
    unsigned int len;

    len = (size + 3) & ~3;
    g_gtend_cd_read_remain = len;
    g_gtend_cd_read_dst_ptr = dst;
    return (len + 2047) / 2048;
}
