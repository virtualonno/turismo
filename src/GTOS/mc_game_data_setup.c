/* File parameters for saving or loading the game data on a memory card. */
#include "memory_card_state.h"
#include "gt_crt.h"
#include "gtos_internal.h"

extern char mc_game_data_title[];

enum {
    MC_GAME_SETUP_MODE_GAME = 0
};

void mc_setup_game_data(int is_load, void (*vsync_func)(void), void (*draw_func)(int, int, int, int))
{
    struct MemoryCardState *card = (struct MemoryCardState *)g_gtos_mc_op_ctx;

    card->buf = g_gtos_mc_save_area;
    card->blocks = 5;
    card->is_load = is_load;
    card->mode = MC_GAME_SETUP_MODE_GAME;
    card->filename = "BISCPS-10045GT";
    crt_strcpy(card->title, mc_game_data_title);
    g_gtos_mc_draw_cb = (int)draw_func;
    g_gtos_mc_busy_vsync_cb = (int)vsync_func;
}
