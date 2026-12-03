#include <sys/types.h>
#include <libetc.h>
#include "boot_internal.h"

#if defined(VERSION_US) || defined(VERSION_EU)
enum {
    BOOT_PAD_STATE_DISCON = 0,
    BOOT_PAD_STATE_FIND_CTP1 = 2,
    BOOT_PAD_STATE_STABLE = 6
};

int PadGetState(int port);

int pad_port_settled(int port)
{
    int bit = port & 4;

    switch (PadGetState((port ^ bit) | (bit << 2))) {
    case BOOT_PAD_STATE_DISCON:
    case BOOT_PAD_STATE_FIND_CTP1:
    case BOOT_PAD_STATE_STABLE:
        return 1;
    default:
        return 0;
    }
}
#endif

void PadStopCom(void);
#if defined(VERSION_US) || defined(VERSION_EU)
int pad_port_settled(int port);
#endif

void pad_shutdown(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    int i;

    do {
        VSync(0);
        for (i = 0; i < 8; i++) {
            if (!pad_port_settled(i)) {
                break;
            }
        }
    } while (i != 8);
#endif
    PadStopCom();
}
