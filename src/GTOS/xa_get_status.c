#include <sys/types.h>
#include <libapi.h>
#include <libcd.h>
#include "gtos_internal.h"

enum {
    GTOS_XA_POLL_IDLE = 0,
    GTOS_XA_POLL_CHECK_END = 15,
    GTOS_XA_POLL_STREAMING = 16
};

int xa_get_status(int poll_cd)
{
    int status;
    unsigned char v2;

    if (disc_check_step() != 0)
        return 3;

    status = 2;
    EnterCriticalSection();
    v2 = *(unsigned char *)&cd_pending_cmd;
    switch (v2) {
    case GTOS_XA_POLL_IDLE:
        status = 0;
        break;
    case GTOS_XA_POLL_STREAMING:
        if (poll_cd != 0) {
            *(char *)&cd_pending_cmd = GTOS_XA_POLL_CHECK_END;
            CdControlF(CdlGetlocL, 0);
        }
        status = 1;
        break;
    }
    ExitCriticalSection();
    return status;
}
