#include <sys/types.h>
#include <libapi.h>
#include "gtmenu_internal.h"


struct McBiosEventDesc {
    int a;
    int b;
    int (*c)(void);
};
static struct McBiosEventDesc k_gtmenu_mc_event_descs[8] = {
    { -268435439, 4, mc_sw_ioe_cb },
    { -268435439, 32768, mc_sw_error_cb },
    { -268435439, 256, mc_sw_timeout_cb },
    { -268435439, 8192, mc_sw_new_cb },
    { -201326591, 4, mc_hw_ioe_cb },
    { -201326591, 32768, mc_hw_error_cb },
    { -201326591, 256, mc_hw_timeout_cb },
    { -201326591, 8192, mc_hw_new_cb },
};

void mc_events_open(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        g_gtmenu_mc_bios_events[i] = open_and_enable_event(k_gtmenu_mc_event_descs[i].a, k_gtmenu_mc_event_descs[i].b, 4096, (int)k_gtmenu_mc_event_descs[i].c);
    }
}

void mc_events_close(void)
{
    int i;
    EnterCriticalSection();
    for (i = 0; i < 8; i++) {
        CloseEvent(g_gtmenu_mc_bios_events[i]);
    }
    ExitCriticalSection();
}
