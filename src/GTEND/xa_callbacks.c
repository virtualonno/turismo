#include <sys/types.h>
#include <libcd.h>
#include "gtend_internal.h"

void xa_set_cd_callbacks(void)
{
    g_cd_lz_abort = 0;
    CdSyncCallback((CdlCB)cd_sync_callback);
    CdReadyCallback((CdlCB)cd_ready_callback);
}

int xa_finish_idle(void)
{
    CdSyncCallback((CdlCB)cd_idle_sync_callback);
    CdReadyCallback(0);
    *(char *)&g_gtend_cd_cmd_state = 0;
    return 0;
}


void xa_mute_and_pause(void)
{
    spu_set_cd_vol_shift(7);
    CdControlF(9, 0);
}


int xa_send_filter(void)
{
    unsigned char file_num;
    unsigned char v2;
    char xa_filter[2];

    file_num = *(unsigned char *)&g_gtend_xa_filter_file;
    v2 = *(unsigned char *)&g_gtend_xa_filter_channel;
    xa_filter[0] = file_num;
    xa_filter[1] = v2;
    spu_set_cd_vol_shift(0);
    CdControlF(0xd, (int)&xa_filter);
    g_cd_lz_abort = 0;
    *(char *)&g_gtend_cd_cmd_state = 0xb;
    return 0xb;
}


int xa_pause_to_idle(void)
{
    xa_mute_and_pause();
    *(char *)&g_gtend_cd_cmd_state = 9;
    return 9;
}


int xa_pause_to_restart(void)
{
    xa_mute_and_pause();
    *(char *)&g_gtend_cd_cmd_state = 0xa;
    return 0xa;
}

int xa_check_end(void *loc)
{
    unsigned int pos;
    unsigned int mask;
    unsigned int start;
    unsigned int end;
    unsigned char state;
    int done;

    pos = CdPosToInt(loc);
    mask = g_gtend_xa_sector_mask;
    start = g_gtend_xa_start_lba;
    end = g_gtend_xa_end_lba;
    pos = (pos & ~mask) | (start & mask);
    g_gtend_xa_current_lba = pos;
    {
        int r;
        if (pos < end) {
            r = 16;
            done = 0;
        } else {
            g_gtend_xa_current_lba = start;
            if (g_gtend_xa_loop_flag == 0) {
                r = xa_pause_to_idle();
            } else {
                r = xa_pause_to_restart();
            }
            done = 1;
        }
        state = r;
    }
    g_cd_lz_abort = done;
    g_gtend_cd_cmd_state = state;
    return state;
}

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

enum {
    GTEND_XA_SYNC_FINISH_IDLE = 9,
    GTEND_XA_SYNC_START_FILTER = 10,
    GTEND_XA_SYNC_SET_MODE = 11,
    GTEND_XA_SYNC_SET_LOC = 12,
    GTEND_XA_SYNC_READ_S = 13,
    GTEND_XA_SYNC_WAIT_READ = 14,
    GTEND_XA_SYNC_CHECK_END = 15,
    GTEND_XA_SYNC_STREAMING = 16,
    GTEND_XA_SYNC_PAUSE_RESTART = 17,
    GTEND_XA_SYNC_PAUSE_STOP = 18
};

enum {
    GTEND_XA_SYNC_REQ_NONE = 0,
    GTEND_XA_SYNC_REQ_RESTART = 1,
    GTEND_XA_SYNC_REQ_STOP = 2
};

void cd_sync_callback(unsigned char intr, int *result)
{
    CdlLOC loc;
    int status;
    int state;
    int req;

    cd_intr = intr;
    status = *result;
    g_gtend_cd_last_result = status;
    if (intr != CdlComplete) {
        cd_disk_error(intr, status);
        return;
    }
    state = g_gtend_cd_cmd_state;
    req = g_gtend_cd_pending_req;
    if (state != GTEND_XA_SYNC_WAIT_READ) {
        g_gtend_cd_pending_req = GTEND_XA_SYNC_REQ_NONE;
        switch (req) {
        case GTEND_XA_SYNC_REQ_RESTART:
            switch (state) {
            case GTEND_XA_SYNC_FINISH_IDLE:
                state = GTEND_XA_SYNC_START_FILTER;
                break;
            case GTEND_XA_SYNC_CHECK_END:
            case GTEND_XA_SYNC_STREAMING:
                state = GTEND_XA_SYNC_PAUSE_RESTART;
                break;
            }
            break;
        case GTEND_XA_SYNC_REQ_STOP:
            switch (state) {
            case GTEND_XA_SYNC_CHECK_END:
            case GTEND_XA_SYNC_STREAMING:
                state = GTEND_XA_SYNC_PAUSE_STOP;
                break;
            default:
                state = GTEND_XA_SYNC_FINISH_IDLE;
                break;
            }
            break;
        }
    }
    switch (state) {
    case GTEND_XA_SYNC_FINISH_IDLE:
        state = xa_finish_idle();
        break;
    case GTEND_XA_SYNC_START_FILTER:
        state = xa_send_filter();
        break;
    case GTEND_XA_SYNC_SET_MODE:
        {
            unsigned char *p = g_gtend_cd_mode_param;
            *p = g_gtend_xa_cd_mode;
            CdControlF(CdlSetmode, p);
        }
        state = GTEND_XA_SYNC_SET_LOC;
        break;
    case GTEND_XA_SYNC_SET_LOC:
        CdControlF(CdlSetloc, (u_char *)CdIntToPos(g_gtend_xa_current_lba, &loc));
        state = GTEND_XA_SYNC_READ_S;
        break;
    case GTEND_XA_SYNC_READ_S:
        CdControlF(CdlReadS, 0);
        state = GTEND_XA_SYNC_WAIT_READ;
        break;
    case GTEND_XA_SYNC_WAIT_READ:
        if (!(*(unsigned char *)result & CdlStatRead)) {
            CdControlF(CdlNop, 0);
        } else {
            CdControlF(CdlGetlocL, 0);
            state = GTEND_XA_SYNC_CHECK_END;
        }
        break;
    case GTEND_XA_SYNC_CHECK_END:
        state = xa_check_end(result);
        break;
    case GTEND_XA_SYNC_STREAMING:
        break;
    case GTEND_XA_SYNC_PAUSE_RESTART:
        state = xa_pause_to_restart();
        break;
    case GTEND_XA_SYNC_PAUSE_STOP:
        state = xa_pause_to_idle();
        break;
    }
    g_gtend_cd_cmd_state = state;
}

extern unsigned char cd_intr;
extern unsigned char g_gtend_cd_pending_req;
extern unsigned char g_gtend_cd_cmd_state;
extern int (*cd_ready_hook)();
extern int g_gtend_cd_last_result;

void cd_ready_callback(unsigned char intr, int *result)
{
    unsigned char buf[8];
    int ret;
    int state;
    int status;

    cd_intr = intr;
    status = *result;
    g_gtend_cd_last_result = status;
    if (intr != CdlDataReady) {
        cd_disk_error(intr, status);
        return;
    }
    CdGetSector(buf, 1);
    state = g_gtend_cd_cmd_state;
    ret = 0;
    if (cd_ready_hook != 0) {
        ret = cd_ready_hook(intr, result, buf);
        if (ret != 0) {
            g_gtend_cd_pending_req = GTEND_XA_SYNC_REQ_STOP;
            if (state == GTEND_XA_SYNC_STREAMING) {
                xa_pause_to_idle();
            }
        }
    }
    if (ret == 0 && (buf[1] & 0x80) == 0 && state == GTEND_XA_SYNC_STREAMING) {
        xa_check_end(buf);
    }
}
