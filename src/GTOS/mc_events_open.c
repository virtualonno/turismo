#include "gtos_internal.h"

extern struct McEventSpec k_gtos_mc_event_specs[];

void mc_events_open(void)
{
    int i;
    for (i = 0; i < 8; i++) {
        g_gtos_mc_event_handles[i] = bios_open_event(k_gtos_mc_event_specs[i].desc, k_gtos_mc_event_specs[i].spec, 4096, (int)k_gtos_mc_event_specs[i].handler);
    }
}
