#include "xa_stream.h"
#include "gtmain_internal.h"
/* XA streaming: install the stream's CD sync and ready callbacks. */

extern u_char g_gtmain_xa_track_finished_flag;

void xa_set_cd_callbacks(void)
{
    g_gtmain_xa_track_finished_flag = 0;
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

extern u_char g_gtmain_xa_filter_file;
extern u_char g_gtmain_xa_filter_channel;

int xa_send_filter(void)
{
    u_char filter[2];

    filter[0] = g_gtmain_xa_filter_file;
    filter[1] = g_gtmain_xa_filter_channel;
    xa_set_cd_volume_shift(0);
    CdControlF(CdlSetfilter, filter);
    g_gtmain_xa_track_finished_flag = 0;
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
