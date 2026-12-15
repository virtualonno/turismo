#include "gt_config.h"
#include <sys/types.h>
#include <libetc.h>
#include "gtmain_internal.h"
void PadStopCom(void);
#if GT_LOCALE_WEST
int pad_port_settled(int port);
#endif
void pad_stop_com(void)
{
#if GT_LOCALE_WEST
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
