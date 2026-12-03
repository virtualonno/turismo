#include <sys/types.h>
#include <libcd.h>
#include "gtos_internal.h"

enum {
    GTOS_XA_SYNC_FINISH = 9,
    GTOS_XA_SYNC_APPLY_FILTER = 10,
    GTOS_XA_SYNC_SET_MODE = 11,
    GTOS_XA_SYNC_SET_LOC = 12,
    GTOS_XA_SYNC_READ_S = 13,
    GTOS_XA_SYNC_WAIT_READ = 14,
    GTOS_XA_SYNC_CHECK_END = 15,
    GTOS_XA_SYNC_STREAMING = 16,
    GTOS_XA_SYNC_PAUSE_LOOP = 17,
    GTOS_XA_SYNC_PAUSE_STOP = 18
};

enum {
    GTOS_XA_SYNC_REQ_NONE = 0,
    GTOS_XA_SYNC_REQ_LOOP = 1,
    GTOS_XA_SYNC_REQ_STOP = 2
};

void xa_stream_on_error(unsigned char intr, int status);
int xa_stream_finish(void);
int xa_apply_filter(void);
int xa_pause_stop(void);
int xa_pause_loop(void);
int xa_check_end(void *);

void xa_stream_sync_cb(unsigned char intr, int *result)
{
    unsigned char loc[4];
    int status;
    int state;
    int req;

    cd_last_intr = intr;
    status = *result;
    g_gtos_cd_last_result_word = status;
    if (intr != CdlComplete) {
        xa_stream_on_error(intr, status);
        return;
    }
    state = cd_pending_cmd;
    req = g_gtos_cd_subrequest_state;
    if (state != GTOS_XA_SYNC_WAIT_READ) {
        g_gtos_cd_subrequest_state = GTOS_XA_SYNC_REQ_NONE;
        switch (req) {
        case GTOS_XA_SYNC_REQ_LOOP:
            switch (state) {
            case GTOS_XA_SYNC_FINISH:
                state = GTOS_XA_SYNC_APPLY_FILTER;
                break;
            case GTOS_XA_SYNC_CHECK_END:
            case GTOS_XA_SYNC_STREAMING:
                state = GTOS_XA_SYNC_PAUSE_LOOP;
                break;
            }
            break;
        case GTOS_XA_SYNC_REQ_STOP:
            switch (state) {
            case GTOS_XA_SYNC_CHECK_END:
            case GTOS_XA_SYNC_STREAMING:
                state = GTOS_XA_SYNC_PAUSE_STOP;
                break;
            default:
                state = GTOS_XA_SYNC_FINISH;
                break;
            }
            break;
        }
    }
    switch (state) {
    case GTOS_XA_SYNC_FINISH:
        state = xa_stream_finish();
        break;
    case GTOS_XA_SYNC_APPLY_FILTER:
        state = xa_apply_filter();
        break;
    case GTOS_XA_SYNC_SET_MODE:
        {
            unsigned char *p = &cd_mode;
            *p = k_gtmain_transmission_left_rect;
            CdControlF(CdlSetmode, p);
        }
        state = GTOS_XA_SYNC_SET_LOC;
        break;
    case GTOS_XA_SYNC_SET_LOC:
        CdControlF(CdlSetloc, (u_char *)CdIntToPos(k_gtmain_footer_choice_right_rect, (CdlLOC *)loc));
        state = GTOS_XA_SYNC_READ_S;
        break;
    case GTOS_XA_SYNC_READ_S:
        CdControlF(CdlReadS, 0);
        state = GTOS_XA_SYNC_WAIT_READ;
        break;
    case GTOS_XA_SYNC_WAIT_READ:
        if (!(*(unsigned char *)result & CdlStatRead)) {
            CdControlF(CdlNop, 0);
        } else {
            CdControlF(CdlGetlocL, 0);
            state = GTOS_XA_SYNC_CHECK_END;
        }
        break;
    case GTOS_XA_SYNC_CHECK_END:
        state = xa_check_end(result);
        break;
    case GTOS_XA_SYNC_STREAMING:
        break;
    case GTOS_XA_SYNC_PAUSE_LOOP:
        state = xa_pause_loop();
        break;
    case GTOS_XA_SYNC_PAUSE_STOP:
        state = xa_pause_stop();
        break;
    }
    cd_pending_cmd = state;
}


void xa_stream_ready_cb(unsigned char status, unsigned char *result)
{
    unsigned char sector[8];
    int state;
    int resultWord;
    int handled;
    int (*callback)(unsigned char, unsigned char *, unsigned char *);

    *(char *)&cd_last_intr = status;
    resultWord = *(int *)result;
    g_gtos_cd_last_result_word = resultWord;
    if (status != CdlDataReady) {
        xa_stream_on_error(status, resultWord);
        return;
    }
    CdGetSector(sector, 1);
    callback = (int (*)(unsigned char, unsigned char *, unsigned char *))g_gtos_cd_sector_callback_2;
    state = *(unsigned char *)&cd_pending_cmd;
    handled = 0;
    if (callback != 0) {
        handled = callback(status, result, sector);
        if (handled != 0) {
            g_gtos_cd_subrequest_state = GTOS_XA_SYNC_REQ_STOP;
            if (state == GTOS_XA_SYNC_STREAMING) {
                xa_pause_stop();
            }
        }
    }
    if (handled == 0) {
        if ((sector[1] & 0x80) == 0 && state == GTOS_XA_SYNC_STREAMING) {
            xa_check_end(sector);
        }
    }
}
