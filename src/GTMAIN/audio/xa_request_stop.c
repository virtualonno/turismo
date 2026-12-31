/* XA streaming: ask the CD callback to stop the stream. */
#include "xa_stream.h"
#include "../gtmain_internal.h"

void xa_request_stop(void)
{
    g_gtmain_xa_pending_request = XA_REQUEST_STOP;
    cd_check_xa_status(1);
}
