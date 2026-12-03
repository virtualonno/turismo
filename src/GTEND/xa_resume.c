#include <sys/types.h>
#include <libapi.h>
#include "gtend_internal.h"

enum {
    GTEND_XA_RESUME_IDLE = 0,
    GTEND_XA_RESUME_CHECK_END = 15,
    GTEND_XA_RESUME_STREAMING = 16
};

enum {
    GTEND_XA_RESUME_REQ_NONE = 0,
    GTEND_XA_RESUME_REQ_RESTART = 1
};

int xa_can_start(int);

static void xa_resume(void)
{
    int state;

    if (cd_probe_poll() != 0) {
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
            xa_install_callbacks();
            xa_start_filter();
            req = GTEND_XA_RESUME_REQ_NONE;
            break;
        default:
            xa_poll_state(1);
            req = GTEND_XA_RESUME_REQ_RESTART;
            break;
        }
        g_gtend_cd_pending_req = req;
    }
    ExitCriticalSection();
}
