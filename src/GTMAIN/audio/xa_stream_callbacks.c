#include "gt_config.h"
#include "xa_stream.h"
#include "../gtmain_internal.h"
#include "cd/cd_decls.h"

/* XA streaming: install the stream's CD sync and ready callbacks. */


void xa_set_cd_callbacks(void)
{
    g_cd_lz_abort = 0;
    CdSyncCallback(xa_sync_callback);
    CdReadyCallback(xa_ready_callback);
}

int xa_restore_cd_callbacks(void)
{
    CdSyncCallback((CdlCB)cd_default_sync_cb);
    CdReadyCallback(0);
    g_gtmain_cd_active_cmd_state = XA_IDLE;
    return XA_IDLE;
}

void xa_pause(void)
{
    xa_set_cd_volume_shift(7);
    CdControlF(CdlPause, 0);
}


int xa_send_filter(void)
{
    u_char filter[2];

    filter[0] = g_gtmain_xa_filter_file;
    filter[1] = g_gtmain_xa_filter_channel;
    xa_set_cd_volume_shift(0);
    CdControlF(CdlSetfilter, filter);
    g_cd_lz_abort = 0;
    g_gtmain_cd_active_cmd_state = XA_WAIT_FILTER;
    return XA_WAIT_FILTER;
}

int xa_pause_for_stop(void)
{
    xa_pause();
    g_gtmain_cd_active_cmd_state = XA_WAIT_STOP_PAUSE;
    return XA_WAIT_STOP_PAUSE;
}

int xa_pause_for_restart(void)
{
    xa_pause();
    g_gtmain_cd_active_cmd_state = XA_WAIT_RESTART_PAUSE;
    return XA_WAIT_RESTART_PAUSE;
}

int gtmain_xa_check_end(CdlLOC *loc)
{
    unsigned int pos;
    unsigned int mask;
    unsigned int start;
    unsigned int end;
    u_char state;
    int done;
    int next;

    pos = CdPosToInt(loc);
    mask = g_gtmain_xa_sector_mask;
    start = g_gtmain_xa_start_sector;
    end = g_gtmain_xa_end_sector;
    pos = (pos & ~mask) | (start & mask);
    g_gtmain_xa_cur_sector = pos;
    if (pos < end) {
        next = XA_READING;
        done = 0;
    } else {
        g_gtmain_xa_cur_sector = start;
        if (xa_repeat == 0) {
            next = xa_pause_for_stop();
        } else {
            next = xa_pause_for_restart();
        }
        done = 1;
    }
    state = next;
    g_cd_lz_abort = done;
    g_gtmain_cd_active_cmd_state = state;
    return state;
}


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


void xa_sync_callback(u_char intr, u_char *result)
{
    CdlLOC loc;
    int result_word;
    int state;
    int request;

    cd_last_intr = intr;
    result_word = *(int *)result;
    g_gtmain_cd_last_status = result_word;
    if (intr != CdlComplete) {
        xa_handle_disc_error(intr, result_word);
        return;
    }
    state = g_gtmain_cd_active_cmd_state;
    request = g_gtmain_xa_pending_request;
    if (state != XA_WAIT_READ) {
        g_gtmain_xa_pending_request = XA_REQUEST_NONE;
        switch (request) {
        case XA_REQUEST_RESTART:
            switch (state) {
            case XA_WAIT_STOP_PAUSE:
                state = XA_WAIT_RESTART_PAUSE;
                break;
            case XA_WAIT_GETLOC:
            case XA_READING:
                state = XA_RESTART;
                break;
            }
            break;
        case XA_REQUEST_STOP:
            switch (state) {
            case XA_WAIT_GETLOC:
            case XA_READING:
                state = XA_STOP;
                break;
            default:
                state = XA_WAIT_STOP_PAUSE;
                break;
            }
            break;
        }
    }
    switch (state) {
    case XA_WAIT_STOP_PAUSE:
        state = xa_restore_cd_callbacks();
        break;
    case XA_WAIT_RESTART_PAUSE:
        state = xa_send_filter();
        break;
    case XA_WAIT_FILTER:
        cd_mode[0] = g_gtmain_xa_cd_mode;
        CdControlF(CdlSetmode, cd_mode);
        state = XA_WAIT_MODE;
        break;
    case XA_WAIT_MODE:
        CdControlF(CdlSetloc, (u_char *)CdIntToPos(g_gtmain_xa_cur_sector, &loc));
        state = XA_WAIT_SETLOC;
        break;
    case XA_WAIT_SETLOC:
        CdControlF(CdlReadS, 0);
        state = XA_WAIT_READ;
        break;
    case XA_WAIT_READ:
        if (!(*result & CdlStatRead)) {
            CdControlF(CdlNop, 0);
        } else {
            CdControlF(CdlGetlocL, 0);
            state = XA_WAIT_GETLOC;
        }
        break;
    case XA_WAIT_GETLOC:
        state = gtmain_xa_check_end((CdlLOC *)result);
        break;
    case XA_READING:
        break;
    case XA_RESTART:
        state = xa_pause_for_restart();
        break;
    case XA_STOP:
        state = xa_pause_for_stop();
        break;
    }
    g_gtmain_cd_active_cmd_state = state;
}

/* XA streaming: the CD ready callback; hands each sector header to the hook, else checks the range end. */

typedef int (*SectorCallback)(u_char intr, u_char *result, CdlLOC *header);

#if GT_LOCALE_WEST
signed char g_gtmain_gamefont_loaded_page = -1;
#endif
char identity_matrix[20] = {
    0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x10, 0x00, 0x00,
};
int g_gtmain_xa_base_lba = 0;
int g_gtmain_xa_track_start_lba = 0;
int g_gtmain_xa_track_byte_size = 0;
SectorCallback g_gtmain_xa_sector_callback = 0;
short xa_repeat = 0;

void xa_ready_callback(u_char intr, u_char *result)
{
    CdlLOC header;
    int handled;
    int state;
    SectorCallback callback;
    int status;

    cd_last_intr = intr;
    status = *(int *)result;
    g_gtmain_cd_last_status = status;
    if (intr != CdlDataReady) {
        xa_handle_disc_error(intr, status);
        return;
    }

    CdGetSector(&header, 1);
    callback = g_gtmain_xa_sector_callback;
    state = g_gtmain_cd_active_cmd_state;
    handled = 0;
    if (callback != 0) {
        handled = callback(intr, result, &header);
        if (handled != 0) {
            g_gtmain_xa_pending_request = XA_REQUEST_STOP;
            if (state == XA_READING) {
                xa_pause_for_stop();
            }
        }
    }
    if (handled == 0 && (header.second & 0x80) == 0 && state == XA_READING) {
        gtmain_xa_check_end(&header);
    }
}
