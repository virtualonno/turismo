#ifdef VERSION_WEST
#include "memory_card_state.h"
#include "region.h"

extern int g_gtos_autoload_timer_us;
extern int g_gtos_autoload_step_us;
extern int g_gtos_mc_busy_vsync_cb;
extern char g_gtos_mc_save_area[];
extern struct MemoryCardState g_gtos_mc_op_ctx;
void mc_init_save_header(void);

enum {
    MC_AUTOLOAD_MODE_GAME = 0
};

int mc_setup_auto_load(void)
{
    struct MemoryCardState *card = &g_gtos_mc_op_ctx;

    card->buf = g_gtos_mc_save_area;
    card->blocks = 5;
    card->is_load = 1;
    card->mode = MC_AUTOLOAD_MODE_GAME;
    card->filename = SAVE_PRODUCT_CODE;
    *(char *)&g_gtos_autoload_timer_us = 0;
    *(char *)&g_gtos_autoload_step_us = 0;
    mc_init_save_header();
    g_gtos_mc_busy_vsync_cb = 0;
    return 0;
}
#endif
