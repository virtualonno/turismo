#include <sys/types.h>
#include <libapi.h>
#include "../gtend_internal.h"
#include "system/system_decls.h"

/* XA streaming: play the set range from its start, restarting a stream already running. */


void xa_play(void)
{
    int state;

    if (cd_poll_disc_ready() != 0) {
        return;
    }
    EnterCriticalSection();
    state = g_gtend_cd_cmd_state;
    g_gtend_xa_current_lba = g_gtend_xa_start_lba;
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
        g_gtend_cd_pending_req = req;
    }
    ExitCriticalSection();
}

enum {
    GTEND_XA_RESUME_IDLE = 0,
    GTEND_XA_RESUME_CHECK_END = 15,
    GTEND_XA_RESUME_STREAMING = 16
};

enum {
    GTEND_XA_RESUME_REQ_NONE = 0,
    GTEND_XA_RESUME_REQ_RESTART = 1
};


static void xa_resume(void)
{
    int state;

    if (cd_poll_disc_ready() != 0) {
        return;
    }
    EnterCriticalSection();
    state = g_gtend_cd_cmd_state;
    if (xa_can_start(state) != 0) {
        int req;
        switch (state) {
        case GTEND_XA_RESUME_CHECK_END:
        case GTEND_XA_RESUME_STREAMING:
            req = GTEND_XA_RESUME_REQ_NONE;
            break;
        case GTEND_XA_RESUME_IDLE:
            xa_set_cd_callbacks();
            xa_send_filter();
            req = GTEND_XA_RESUME_REQ_NONE;
            break;
        default:
            cd_check_xa_status(1);
            req = GTEND_XA_RESUME_REQ_RESTART;
            break;
        }
        g_gtend_cd_pending_req = req;
    }
    ExitCriticalSection();
}
