#include <sys/types.h>
#include <libapi.h>
#include <libcd.h>
#include "gtend_internal.h"

/* CdSyncCallback while the CD is idle: record the interrupt and status, and
   report an opened shell. */



int cd_idle_sync_callback(unsigned char intr, int *result)
{
    int status;

    cd_intr = intr;
    status = *result;
    g_gtend_cd_last_result = status;
    status &= CdlStatShellOpen;
    if (status != 0) {
        status = cd_on_shell_open();
    }
    return status;
}

void spu_set_cd_vol_shift(int shift)
{
    short *spu;
    int v;

    v = g_gtend_cd_audio_volume;
    do {
        spu = (short *)0x1f801c00;
    } while (0);
    v >>= shift;
    spu[216] = v;
    spu[217] = v;
}

int cd_read_finish_idle(void)
{
    CdSyncCallback((int)cd_idle_sync_callback);
    CdReadyCallback(0);
    *(char *)&g_gtend_cd_cmd_state = 0;
    return 0;
}

void cd_read_pause(void)
{
    CdReadyCallback(0);
    CdControlF(9, 0);
}

/* A CD interrupt a read did not expect: on a disk error, records whether the
   shell was opened and stops the read. Returns the read's next state. */



int cd_read_disk_error(int intr, int status)
{
    int state;

    if (intr == CdlDiskError) {
        if ((status & CdlStatShellOpen) != 0) {
            *(char *)&g_gtend_cd_error_code = 4;
            cd_on_shell_open();
            state = cd_read_finish_idle();
        } else {
            *(char *)&g_gtend_cd_error_code = 2;
            state = cd_read_stop_to_idle();
        }
    } else {
        state = 5;
    }
    return state;
}

int cd_read_seek(void)
{
    int lba;
    int v2;
    int cd_loc;

    lba = g_gtend_cd_read_lba;
    *(char *)&g_gtend_cd_error_code = 0;
    v2 = CdIntToPos(lba, (int)&cd_loc);
    CdControlF(2, v2);
    *(char *)&g_gtend_cd_cmd_state = 3;
    return 3;
}

int cd_read_stop_to_idle(void)
{
    cd_read_pause();
    *(char *)&g_gtend_cd_cmd_state = 1;
    return 1;
}

int cd_read_stop_to_reseek(void)
{
    cd_read_pause();
    *(char *)&g_gtend_cd_cmd_state = 2;
    return 2;
}

enum {
    GTEND_CD_READ_IDLE = 0,
    GTEND_CD_READ_FINISH_IDLE = 1,
    GTEND_CD_READ_SEEK = 2,
    GTEND_CD_READ_SET_MODE = 3,
    GTEND_CD_READ_START = 4,
    GTEND_CD_READ_WAIT_ACK = 5,
    GTEND_CD_READ_READING = 6,
    GTEND_CD_READ_PAUSE_SEEK = 7,
    GTEND_CD_READ_PAUSE_STOP = 8
};

enum {
    GTEND_CD_REQ_NONE = 0,
    GTEND_CD_REQ_RESEEK = 1,
    GTEND_CD_REQ_STOP = 2
};

extern unsigned char cd_intr;
extern unsigned char g_gtend_cd_pending_req;
extern unsigned char g_gtend_cd_error_code;
extern unsigned char g_gtend_cd_cmd_state;
/* Array view matches original address materialization in cd_read_sync_callback. */
extern unsigned char g_gtend_cd_mode_param[];
extern int (*g_gtend_cd_sector_callback)(void);
extern int g_gtend_cd_last_result;
extern unsigned int g_gtend_cd_read_remain;
extern int g_gtend_cd_read_lba;
extern char *g_gtend_cd_read_dst_ptr;
int cd_poll_disc_ready(void);
static void cd_read_ready_callback(unsigned char, int *);

static void cd_read_sync_callback(unsigned char intr, int *result)
{
    int state;
    int req;
    int status;

    cd_intr = intr;
    status = *result;
    g_gtend_cd_last_result = status;
    if (intr != CdlComplete) {
        cd_read_disk_error(intr, status);
        return;
    }
    state = g_gtend_cd_cmd_state;
    req = g_gtend_cd_pending_req;
    if (state != GTEND_CD_READ_WAIT_ACK) {
        g_gtend_cd_pending_req = GTEND_CD_REQ_NONE;
        switch (req) {
        case GTEND_CD_REQ_RESEEK:
            if (state == GTEND_CD_READ_READING) {
                state = GTEND_CD_READ_PAUSE_SEEK;
            } else {
                state = GTEND_CD_READ_SEEK;
            }
            break;
        case GTEND_CD_REQ_STOP:
            if (state == GTEND_CD_READ_READING) {
                state = GTEND_CD_READ_PAUSE_STOP;
            } else {
                state = GTEND_CD_READ_FINISH_IDLE;
            }
            break;
        }
    }
    switch (state) {
    case GTEND_CD_READ_FINISH_IDLE: state = cd_read_finish_idle(); break;
    case GTEND_CD_READ_SEEK: state = cd_read_seek(); break;
    case GTEND_CD_READ_SET_MODE:
        g_gtend_cd_mode_param[0] = CdlModeSpeed | CdlModeSize1;
        CdControlF(CdlSetmode, g_gtend_cd_mode_param);
        state = GTEND_CD_READ_START;
        break;
    case GTEND_CD_READ_START:
        CdReadyCallback((CdlCB)cd_read_ready_callback);
        CdControlF(CdlReadN, 0);
        state = GTEND_CD_READ_WAIT_ACK;
        break;
    case GTEND_CD_READ_WAIT_ACK: state = GTEND_CD_READ_READING; break;
    case GTEND_CD_READ_PAUSE_SEEK: state = cd_read_stop_to_reseek(); break;
    case GTEND_CD_READ_PAUSE_STOP: state = cd_read_stop_to_idle(); break;
    }
    g_gtend_cd_cmd_state = state;
}

static void cd_read_ready_callback(unsigned char intr, int *result)
{
    int buf[32];
    int status;
    int req;
    int pos;

    cd_intr = intr;
    status = *result;
    req = g_gtend_cd_pending_req;
    g_gtend_cd_last_result = status;
    if (intr != CdlDataReady) {
        cd_read_disk_error(intr, status);
        return;
    }
    switch (req) {
    case GTEND_CD_REQ_RESEEK: cd_read_stop_to_reseek(); return;
    case GTEND_CD_REQ_STOP: cd_read_stop_to_idle(); return;
    }
    CdGetSector(buf, 3);
    pos = g_gtend_cd_read_lba;
    if (pos != CdPosToInt((CdlLOC *)buf)) {
        g_gtend_cd_error_code = 3;
        cd_read_stop_to_reseek();
        return;
    }
    pos++;
    g_gtend_cd_read_lba = pos;
    if (g_gtend_cd_sector_callback() != 0) {
        cd_read_stop_to_idle();
    }
}

int cd_read_default_sector_cb(void)
{
    unsigned int rem = g_gtend_cd_read_remain;
    char *dst = g_gtend_cd_read_dst_ptr;
    unsigned int n = 2048;

    if (rem < 2048) {
        n = (rem + 3) & -4;
    }
    CdGetSector(dst, n >> 2);
    dst += n;
    rem -= n;
    g_gtend_cd_read_dst_ptr = dst;
    g_gtend_cd_read_remain = rem;
    return rem == 0;
}

int cd_read_can_start(int cmd_state)
{
    int can_start;

    if (cmd_state == 0 || (unsigned char)((unsigned int)(cmd_state - 0x1) < 8) != 0) {
        can_start = 1;
    } else {
        can_start = 0;
    }
    return can_start;
}

void cd_read_start_lba(int lba)
{
    if (cd_poll_disc_ready() != 0) {
        g_gtend_cd_error_code = 4;
        return;
    }
    EnterCriticalSection();
    if (cd_read_can_start(g_gtend_cd_cmd_state) != 0) {
        int req = 1;
        g_gtend_cd_read_lba = lba;
        if (g_gtend_cd_cmd_state == 0) {
            CdSyncCallback((CdlCB)cd_read_sync_callback);
            CdReadyCallback(0);
            cd_read_seek();
            req = 0;
        }
        g_gtend_cd_pending_req = req;
    } else {
        g_gtend_cd_error_code = 1;
    }
    ExitCriticalSection();
}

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
    int state;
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


int cd_set_sector_cb(int callback)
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
    cd_read_start_lba(lba);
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
