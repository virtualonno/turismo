#include "gt_config.h"
#include "input/input_decls.h"
#if GT_LOCALE_WEST

enum {
    PAD_IDLE_STATE_DISCON = 0,
    PAD_IDLE_STATE_FIND_CTP1 = 2,
    PAD_IDLE_STATE_STABLE = 6
};

int pad_port_is_idle(int port)
{
    int bit = port & 4;

    switch (PadGetState((port ^ bit) | (bit << 2))) {
    case PAD_IDLE_STATE_DISCON:
    case PAD_IDLE_STATE_FIND_CTP1:
    case PAD_IDLE_STATE_STABLE:
        return 1;
    default:
        return 0;
    }
}
#endif
