/* Memory-card event handler table and key-repeat timing defaults. */
#include "input/player_pad.h"
#include "../gtos_internal.h"
#include "../gtos_domain_decls.h"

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

KeyRepeat g_key_repeat_default = { 30, 10, 0 };


