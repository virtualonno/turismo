#include <sys/types.h>
#include <libapi.h>
#include "gtmenu_internal.h"

int mc_port_to_channel(int port) __asm__("mc_slot_to_channel");
#include "common_mc_port_to_channel.inl"

extern unsigned short g_gtmenu_mc_event_bits;

enum {
    MC_POLL_ALL = 1,
    MC_POLL_SW_ONLY = 2,
    MC_POLL_HW_ONLY = 3
};

int mc_poll_events_gtmenu(int mode)
{
    int events;
    do {
        EnterCriticalSection();
        events = g_gtmenu_mc_event_bits;
        g_gtmenu_mc_event_bits = 0;
        ExitCriticalSection();
        switch (mode) {
        default: return events;
        case MC_POLL_ALL: break;
        case MC_POLL_SW_ONLY: events &= 15; break;
        case MC_POLL_HW_ONLY: events &= 240; break;
        }
    } while (!events);
    return events;
}
