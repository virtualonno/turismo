#if defined(VERSION_US) || defined(VERSION_EU)
enum {
    GTOS_STOP_PAD_DISCON = 0,
    GTOS_STOP_PAD_FIND_CTP1 = 2,
    GTOS_STOP_PAD_STABLE = 6
};

int PadGetState(int port);
int pad_port_is_ready(int port)
{
    int bit = port & 4;

    switch (PadGetState((port ^ bit) | (bit << 2))) {
    case GTOS_STOP_PAD_DISCON:
    case GTOS_STOP_PAD_FIND_CTP1:
    case GTOS_STOP_PAD_STABLE:
        return 1;
    default:
        return 0;
    }
}
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
#include <sys/types.h>
#include <libetc.h>
void PadStopCom(void);
int pad_port_is_ready(int port);
void pad_wait_and_stop(void)
{
    int i;

    do {
        VSync(0);
        for (i = 0; i < 8; i++) {
            if (!pad_port_is_ready(i)) {
                break;
            }
        }
    } while (i != 8);
    PadStopCom();
}
#endif
