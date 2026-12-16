#include <sys/types.h>
#include <libapi.h>
#include "gtos_internal.h"
#include "gtos_xa_stream_callbacks.h"
#include "xa_stream_start.h"

enum {
    GTOS_XA_START_IDLE = 0,
    GTOS_XA_START_CHECK_END = 15,
    GTOS_XA_START_STREAMING = 16
};

enum {
    GTOS_XA_START_REQ_NONE = 0,
    GTOS_XA_START_REQ_RESTART = 1
};

int xa_can_start(int state);


void cd_stream_restart(void)
{
    int state;

    if (disc_check_step() != 0) {
        return;
    }
    EnterCriticalSection();
    state = cd_pending_cmd;
    g_gtos_xa_cur_lba = g_gtos_xa_start_lba;
    if (xa_can_start(state) != 0) {
        int req;
        if (state == 0) {
            xa_install_callbacks();
            xa_apply_filter();
            req = 0;
        } else {
            xa_get_status(1);
            req = 1;
        }
        g_gtos_cd_subrequest_state = req;
    }
    ExitCriticalSection();
}

void xa_stream_start(void)
{
    int state;

    if (disc_check_step() != 0) {
        return;
    }
    EnterCriticalSection();
    state = cd_pending_cmd;
    if (xa_can_start(state) != 0) {
        int req;
        switch (state) {
        case GTOS_XA_START_CHECK_END:
        case GTOS_XA_START_STREAMING:
            req = GTOS_XA_START_REQ_NONE;
            break;
        case GTOS_XA_START_IDLE:
            xa_install_callbacks();
            xa_apply_filter();
            req = GTOS_XA_START_REQ_NONE;
            break;
        default:
            xa_get_status(1);
            req = GTOS_XA_START_REQ_RESTART;
            break;
        }
        g_gtos_cd_subrequest_state = req;
    }
    ExitCriticalSection();
}
