#ifdef VERSION_EU
#include "memory_card_state.h"

extern int g_gtos_autoload_timer_eu;
extern int g_gtos_autoload_step_eu;
void mc_init_save_header();

enum {
    MC_AUTOLOAD_EU_MODE_GAME = 0
};

int mc_setup_auto_load(void)
{
    g_gtos_eu_mc_op_state.buf = g_gtos_eu_mc_save_area;
    g_gtos_eu_mc_op_state.blocks = 5;
    g_gtos_eu_mc_op_state.is_load = 1;
    g_gtos_eu_mc_op_state.mode = MC_AUTOLOAD_EU_MODE_GAME;
    g_gtos_eu_mc_op_state.filename = "BESCES-00984GT";
    *(char *)&g_gtos_autoload_timer_eu = 0;
    *(char *)&g_gtos_autoload_step_eu = 0;
    mc_init_save_header();
    g_gtos_eu_vsync_callback_ptr = 0;
    return 0;
}
#endif
