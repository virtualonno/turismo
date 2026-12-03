#include <sys/types.h>
#include <libapi.h>
#include "gtmain_internal.h"
extern unsigned char g_gtmain_xa_pending_request;
enum {
    GTMAIN_CD_CANCEL_NONE = 0,
    GTMAIN_CD_CANCEL_STOP = 2
};

static void cd_read_cancel(void)
{
    unsigned char state;
    int pending;

    EnterCriticalSection();
    state = *(unsigned char *)&g_gtmain_cd_active_cmd_state;
    if (cd_is_read_state(state) != 0) {
        pending = GTMAIN_CD_CANCEL_STOP;
        if (state == 0) {
            pending = GTMAIN_CD_CANCEL_NONE;
        } else if (state == 6) {
            cd_read_stop_async();
            pending = GTMAIN_CD_CANCEL_NONE;
        }
        g_gtmain_xa_pending_request = pending;
    }
    ExitCriticalSection();
}
