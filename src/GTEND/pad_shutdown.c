#include <sys/types.h>
#include <libetc.h>
#include "gtend_internal.h"

void PadStopCom(void);

#if defined(VERSION_US) || defined(VERSION_EU)
enum {
    GTEND_SHUTDOWN_PAD_DISCON = 0,
    GTEND_SHUTDOWN_PAD_FIND_CTP1 = 2,
    GTEND_SHUTDOWN_PAD_STABLE = 6
};

int PadGetState(int port);

/* Whether one of the eight controller ports has settled: nothing connected, or a state libpad stays in. */
int pad_port_is_settled(int port)
{
    int tap = port & 4;

    port ^= tap;
    port |= tap << 2;
    switch (PadGetState(port)) {
    case GTEND_SHUTDOWN_PAD_DISCON:
    case GTEND_SHUTDOWN_PAD_FIND_CTP1:
    case GTEND_SHUTDOWN_PAD_STABLE:
        return 1;
    }
    return 0;
}
#endif

void pad_shutdown(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    int i;

    do {
        VSync(0);
        for (i = 0; i < 8; i++) {
            if (!pad_port_is_settled(i)) {
                break;
            }
        }
    } while (i != 8);
#endif
    PadStopCom();
}
