#include <sys/types.h>
#include <libapi.h>
#include <libcd.h>
#include "psx_hw.h"
#include "gtmain_internal.h"

enum {
    GTMAIN_CD_CMD_IDLE = 0,
    GTMAIN_CD_CMD_STOPPING = 1,
    GTMAIN_CD_CMD_RETRYING = 2,
    GTMAIN_CD_CMD_SEEKING = 3
};

int cd_read_is_idle(void)
{
    return (unsigned char)(*(ISR_VOLATILE unsigned char *)&g_gtmain_cd_active_cmd_state == GTMAIN_CD_CMD_IDLE);
}

int cd_copy_sector_cb(void);

int cd_set_sector_cb(int callback)
{
    int prev_cb;
    int v2;

    prev_cb = g_gtmain_cd_ready_handler;
    if (callback == 0) {
        v2 = (int)cd_copy_sector_cb;
    } else {
        v2 = callback;
    }
    g_gtmain_cd_ready_handler = v2;
    return prev_cb;
}

/* Starts an asynchronous CD read of size bytes from sector lba into dst. */
int cd_set_read_buffer(char *dst_buf, int byte_len);
void cd_read_start(int dst, int lba, int size)
{
    cd_set_read_buffer((char *)dst, size);
    cd_read_start_lba(lba);
}

int cd_read_wait(void)
{
    do {
    } while (cd_read_is_idle() == 0);
    return *(ISR_VOLATILE unsigned char *)&g_gtmain_cd_status_code;
}

int cd_read_finish(void)
{
    CdSyncCallback((int)cd_default_sync_cb);
    CdReadyCallback(0);
    *(char *)&g_gtmain_cd_active_cmd_state = GTMAIN_CD_CMD_IDLE;
    return 0;
}

void cd_read_pause(void)
{
    CdReadyCallback(0);
    CdControlF(9, 0);
}

int cd_read_stop_async(void);
int cd_reset_disc_state();
int cd_read_handle_error(int intr_status, int cd_status)
{
    int next_state;

    if (intr_status == 5) {
        if ((cd_status & 0x10) != 0) {
            *(char *)&g_gtmain_cd_status_code = 4;
            cd_reset_disc_state();
            next_state = cd_read_finish();
        } else {
            *(char *)&g_gtmain_cd_status_code = 2;
            next_state = cd_read_stop_async();
        }
    } else {
        next_state = 5;
    }
    return next_state;
}

int cd_read_seek_gtmain(void)
{
    int lba;
    int v2;
    int cd_loc;

    lba = g_gtmain_cd_read_lba;
    *(char *)&g_gtmain_cd_status_code = 0;
    v2 = CdIntToPos(lba, (int)&cd_loc);
    CdControlF(2, v2);
    *(char *)&g_gtmain_cd_active_cmd_state = GTMAIN_CD_CMD_SEEKING;
    return 3;
}

int cd_read_stop_async(void)
{
    cd_read_pause();
    *(char *)&g_gtmain_cd_active_cmd_state = GTMAIN_CD_CMD_STOPPING;
    return 1;
}

int cd_read_retry_async(void)
{
    cd_read_pause();
    *(char *)&g_gtmain_cd_active_cmd_state = GTMAIN_CD_CMD_RETRYING;
    return 2;
}

extern unsigned char cd_last_intr;
extern unsigned char g_gtmain_xa_pending_request;
extern unsigned char g_gtmain_cd_status_code;
extern unsigned char g_gtmain_cd_active_cmd_state;
extern unsigned char cd_mode[];
extern int (*g_gtmain_cd_ready_handler)(void);
extern int g_gtmain_cd_last_status;
extern unsigned int g_gtmain_cd_read_rem_bytes;
extern int g_gtmain_cd_read_lba;
extern char *g_gtmain_cd_read_dst_ptr;
int cd_poll_disc_ready(void);
static void cd_read_ready_cb_gtmain(unsigned char intr, int *result);

enum {
    CD_READ_STATE_FINISH = 1,
    CD_READ_STATE_SEEK = 2,
    CD_READ_STATE_SETMODE = 3,
    CD_READ_STATE_START = 4,
    CD_READ_STATE_WAIT_SYNC = 5,
    CD_READ_STATE_STREAMING = 6,
    CD_READ_STATE_RETRY = 7,
    CD_READ_STATE_STOP = 8
};

enum {
    CD_READ_REQ_NONE = 0,
    CD_READ_REQ_RETRY = 1,
    CD_READ_REQ_STOP = 2
};

static void cd_read_sync_cb_gtmain(unsigned char intr, int *result)
{
    int res;
    int state;
    int cmd;

    cd_last_intr = intr;
    res = *result;
    g_gtmain_cd_last_status = res;
    if (intr != CdlComplete) {
        cd_read_handle_error(intr, res);
        return;
    }
    state = g_gtmain_cd_active_cmd_state;
    cmd = g_gtmain_xa_pending_request;
    if (state != CD_READ_STATE_WAIT_SYNC) {
        g_gtmain_xa_pending_request = CD_READ_REQ_NONE;
        switch (cmd) {
        case CD_READ_REQ_RETRY:
            if (state == CD_READ_STATE_STREAMING) {
                state = CD_READ_STATE_RETRY;
            } else {
                state = CD_READ_STATE_SEEK;
            }
            break;
        case CD_READ_REQ_STOP:
            if (state == CD_READ_STATE_STREAMING) {
                state = CD_READ_STATE_STOP;
            } else {
                state = CD_READ_STATE_FINISH;
            }
            break;
        }
    }
    switch (state) {
    case CD_READ_STATE_FINISH:
        state = cd_read_finish();
        break;
    case CD_READ_STATE_SEEK:
        state = cd_read_seek_gtmain();
        break;
    case CD_READ_STATE_SETMODE:
        cd_mode[0] = 0xa0;
        CdControlF(CdlSetmode, (int)cd_mode);
        state = CD_READ_STATE_START;
        break;
    case CD_READ_STATE_START:
        CdReadyCallback((int)cd_read_ready_cb_gtmain);
        CdControlF(CdlReadN, 0);
        state = CD_READ_STATE_WAIT_SYNC;
        break;
    case CD_READ_STATE_WAIT_SYNC:
        state = CD_READ_STATE_STREAMING;
        break;
    case CD_READ_STATE_RETRY:
        state = cd_read_retry_async();
        break;
    case CD_READ_STATE_STOP:
        state = cd_read_stop_async();
        break;
    }
    g_gtmain_cd_active_cmd_state = state;
}


static void cd_read_ready_cb_gtmain(unsigned char intr, int *result)
{
    int buf[32];
    int status;
    int req;
    int pos;

    cd_last_intr = intr;
    status = *result;
    req = g_gtmain_xa_pending_request;
    g_gtmain_cd_last_status = status;
    if (intr != CdlDataReady) {
        cd_read_handle_error(intr, status);
        return;
    }
    switch (req) {
    case CD_READ_REQ_RETRY: cd_read_retry_async(); return;
    case CD_READ_REQ_STOP: cd_read_stop_async(); return;
    }
    CdGetSector(buf, 3);
    pos = g_gtmain_cd_read_lba;
    if (pos != CdPosToInt(buf)) {
        g_gtmain_cd_status_code = 3;
        cd_read_retry_async();
        return;
    }
    pos++;
    g_gtmain_cd_read_lba = pos;
    if (g_gtmain_cd_ready_handler() != 0) {
        cd_read_stop_async();
    }
}

int cd_copy_sector_cb(void)
{
    unsigned int rem = g_gtmain_cd_read_rem_bytes;
    char *dst = g_gtmain_cd_read_dst_ptr;
    unsigned int chunk = 2048;

    if (rem < 2048) {
        chunk = (rem + 3) & ~3;
    }
    CdGetSector(dst, chunk >> 2);
    dst += chunk;
    rem -= chunk;
    g_gtmain_cd_read_dst_ptr = dst;
    g_gtmain_cd_read_rem_bytes = rem;
    return rem == 0;
}

int cd_is_read_state(int cmd_state)
{
    int in_read;

    if (cmd_state == 0 || (unsigned char)((unsigned int)(cmd_state - 0x1) < 8) != 0) {
        in_read = 1;
    } else {
        in_read = 0;
    }
    return in_read;
}

void cd_read_start_lba(int lba)
{
    if (cd_poll_disc_ready() != 0) {
        g_gtmain_cd_status_code = 4;
        return;
    }
    EnterCriticalSection();
    if (cd_is_read_state(g_gtmain_cd_active_cmd_state) != 0) {
        int state = 1;
        g_gtmain_cd_read_lba = lba;
        if (g_gtmain_cd_active_cmd_state == 0) {
            CdSyncCallback((int)cd_read_sync_cb_gtmain);
            CdReadyCallback(0);
            cd_read_seek_gtmain();
            state = 0;
        }
        g_gtmain_xa_pending_request = state;
    } else {
        g_gtmain_cd_status_code = 1;
    }
    ExitCriticalSection();
}
