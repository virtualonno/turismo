#include "gtend_internal.h"

enum {
    GTEND_XA_STOP_REQ_STOP = 2
};

void xa_request_stop(void)
{
    g_gtend_cd_pending_req = GTEND_XA_STOP_REQ_STOP;
    xa_poll_state(1);
}
