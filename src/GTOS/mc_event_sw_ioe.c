#include "gtos_internal.h"

void mc_event_set_flag(unsigned short flag);

void mc_event_sw_ioe(void)
{
    mc_event_set_flag(1);
}

void mc_event_sw_err(void)
{
    mc_event_set_flag(2);
}

void mc_event_sw_timeout(void)
{
    mc_event_set_flag(4);
}

void mc_event_sw_new(void)
{
    mc_event_set_flag(8);
}

void mc_event_hw_ioe(void)
{
    mc_event_set_flag(0x10);
}

void mc_event_hw_err(void)
{
    mc_event_set_flag(0x20);
}

void mc_event_hw_timeout(void)
{
    mc_event_set_flag(0x40);
}

void mc_event_hw_new(void)
{
    mc_event_set_flag(0x80);
}

extern struct McEventSpec k_gtos_mc_event_specs[];

void mc_events_open(void)
{
    int i;
    for (i = 0; i < 8; i++) {
        g_gtos_mc_event_handles[i] = bios_open_event(k_gtos_mc_event_specs[i].desc, k_gtos_mc_event_specs[i].spec, 4096, (int)k_gtos_mc_event_specs[i].handler);
    }
}
