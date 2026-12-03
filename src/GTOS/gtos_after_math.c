/* GTOS memory-card event handler table and key-repeat defaults (100 B, shared JP/US/EU). */
#include "player_pad.h"
#include "gtos_internal.h"

struct McEventSpec k_gtos_mc_event_specs[8] = {
    { 0xf0000011, 0x00000004, mc_event_sw_ioe },
    { 0xf0000011, 0x00008000, mc_event_sw_err },
    { 0xf0000011, 0x00000100, mc_event_sw_timeout },
    { 0xf0000011, 0x00002000, mc_event_sw_new },
    { 0xf4000001, 0x00000004, mc_event_hw_ioe },
    { 0xf4000001, 0x00008000, mc_event_hw_err },
    { 0xf4000001, 0x00000100, mc_event_hw_timeout },
    { 0xf4000001, 0x00002000, mc_event_hw_new },
};

KeyRepeat g_gtos_key_repeat_default = { 30, 10, 0 };

asm("\t.globl\tg_gtos_pad_repeat_delay_us\n"
    "g_gtos_pad_repeat_delay_us = g_gtos_key_repeat_default\n"
    "\t.globl\tg_gtos_pad_repeat_delay_eu\n"
    "g_gtos_pad_repeat_delay_eu = g_gtos_key_repeat_default\n"
    "\t.globl\tg_gtos_key_repeat_interval\n"
    "g_gtos_key_repeat_interval = g_gtos_key_repeat_default + 1\n"
    "\t.globl\tg_gtos_pad_repeat_interval_us\n"
    "g_gtos_pad_repeat_interval_us = g_gtos_key_repeat_default + 1\n"
    "\t.globl\tg_gtos_pad_repeat_interval_eu\n"
    "g_gtos_pad_repeat_interval_eu = g_gtos_key_repeat_default + 1\n");
