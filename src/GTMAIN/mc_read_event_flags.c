#include <sys/types.h>
#include <libapi.h>
#include "gtmain_internal.h"

extern unsigned short g_gtmain_mc_event_flags;

enum {
    MC_EV_POLL_ALL = 1,
    MC_EV_POLL_SW_ONLY = 2,
    MC_EV_POLL_HW_ONLY = 3
};

int mc_read_event_flags(int mode)
{
    int status;

    do {
        EnterCriticalSection();
        status = g_gtmain_mc_event_flags;
        g_gtmain_mc_event_flags = 0;
        ExitCriticalSection();
        switch (mode) {
        case MC_EV_POLL_ALL:
            break;
        case MC_EV_POLL_SW_ONLY:
            status &= 0xf;
            break;
        case MC_EV_POLL_HW_ONLY:
            status &= 0xf0;
            break;
        default:
            goto done;
        }
    } while (status == 0);
done:
    return status;
}
