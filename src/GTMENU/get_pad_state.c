#include "gtmenu_internal.h"

extern char g_gtmenu_pad_state_port0[];
extern char g_gtmenu_pad_state_port1[];

int get_pad_state(int port)
{
    int state;

    state = (int)g_gtmenu_pad_state_port1;
    if (port == 0) {
        state = (int)g_gtmenu_pad_state_port0;
    }
    return state;
}
