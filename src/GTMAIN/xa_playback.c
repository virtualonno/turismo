#include <sys/types.h>
#include <libapi.h>
#include "xa_stream.h"
#include "gtmain_internal.h"

/* XA streaming: play the set range from its start, restarting a stream already running. */

extern unsigned char g_gtmain_xa_pending_request;
int xa_can_start(int state);
int cd_poll_disc_ready(void);
void xa_set_cd_callbacks(void);
int xa_send_filter(void);

void xa_play(void)
{
    int state;

    if (cd_poll_disc_ready() != 0) {
        return;
    }
    EnterCriticalSection();
    state = g_gtmain_cd_active_cmd_state;
    g_gtmain_xa_cur_sector = g_gtmain_xa_start_sector;
    if (xa_can_start(state) != 0) {
        int req;
        if (state == 0) {
            xa_set_cd_callbacks();
            xa_send_filter();
            req = 0;
        } else {
            cd_check_xa_status(1);
            req = 1;
        }
        g_gtmain_xa_pending_request = req;
    }
    ExitCriticalSection();
}

/* XA streaming: start the stream from the current read position unless it is already reading. */

int cd_check_xa_status(int issue_poll);

void xa_resume(void)
{
    int state;

    if (cd_poll_disc_ready() != 0) {
        return;
    }
    EnterCriticalSection();
    state = g_gtmain_cd_active_cmd_state;
    if (xa_can_start(state) != 0) {
        int req;
        switch (state) {
        case XA_WAIT_GETLOC:
        case XA_READING:
            req = XA_REQUEST_NONE;
            break;
        case XA_IDLE:
            xa_set_cd_callbacks();
            xa_send_filter();
            req = XA_REQUEST_NONE;
            break;
        default:
            cd_check_xa_status(1);
            req = XA_REQUEST_RESTART;
            break;
        }
        g_gtmain_xa_pending_request = req;
    }
    ExitCriticalSection();
}
