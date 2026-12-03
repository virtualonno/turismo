#include <sys/types.h>
#include <libapi.h>
#include "gtos_internal.h"

extern unsigned short g_gtos_mc_event_mask;

enum {
    MC_EV_CONSUME_POLL = 0,
    MC_EV_CONSUME_WAIT_ANY = 1,
    MC_EV_CONSUME_WAIT_SW = 2,
    MC_EV_CONSUME_WAIT_HW = 3
};

int mc_event_consume(int mode)
{
    int result;

    for (;;) {
        EnterCriticalSection();
        result = g_gtos_mc_event_mask;
        g_gtos_mc_event_mask = 0;
        ExitCriticalSection();

        switch (mode) {
        case MC_EV_CONSUME_WAIT_ANY:
            break;
        case MC_EV_CONSUME_WAIT_SW:
            result &= 0xf;
            break;
        case MC_EV_CONSUME_WAIT_HW:
            result &= 0xf0;
            break;
        default:
            goto done;
        }
        if (result)
            break;
    }
done:
    return result;
}
