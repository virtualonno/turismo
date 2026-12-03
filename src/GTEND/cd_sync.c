#include <sys/types.h>
#include <libcd.h>
#include "gtend_internal.h"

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
        state = xa_start_filter();
        break;
    case GTEND_XA_SYNC_SET_MODE:
        {
            unsigned char *p = &g_gtend_cd_mode_param;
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
int xa_pause_to_idle(void);
int xa_check_end(void *);
void cd_disk_error(unsigned char, int);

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
