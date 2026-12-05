/* Memory-card screen with externally defined caption strings. */
#define GTOS_MC_JOINED
#define GTMAIN_EXTERNAL_MC_STRINGS
extern char k_gtos_mc_title_save_replay_jp[];
extern char k_gtmain_mc_delete_replay_title[];
extern char k_gtmain_mc_edit_replay_title[];
extern char k_gtos_mc_title_load_replay_jp[];
extern char k_gtos_mc_title_load_ghost_jp[];
extern char k_gtos_mc_jp_str_card1[];
extern char k_gtos_mc_jp_str_card2[];
extern char k_gtos_mc_jp_str_select_slot_prompt[];
extern char k_gtos_mc_jp_str_searching[];
extern char k_gtos_mc_jp_str_no_card[];
extern char k_gtos_mc_jp_str_card_corrupted[];
extern char k_gtos_mc_jp_str_card_unformatted[];
extern char k_gtos_mc_jp_str_format_confirm[];
extern char k_gtos_mc_jp_str_formatting[];
extern char k_gtos_mc_jp_str_format_failed[];
extern char k_gtos_mc_jp_str_insufficient_blocks[];
extern char k_gtos_mc_jp_str_save_failed[];
extern char k_gtos_mc_jp_str_save_again_confirm[];
extern char k_gtos_mc_jp_str_game_data_exists[];
extern char k_gtos_mc_jp_str_overwrite_confirm[];
extern char k_gtos_mc_jp_str_saving[];
extern char k_gtos_mc_jp_str_save_complete[];
extern char k_gtos_mc_rename_complete_status_jp[];
extern char k_gtos_mc_jp_str_delete_complete[];
extern char k_gtos_mc_jp_str_load_confirm[];
extern char k_gtos_mc_jp_str_no_replay_data[];
extern char k_gtos_mc_jp_str_no_setting_data[];
extern char k_gtos_mc_jp_str_no_game_data[];
extern char k_gtos_mc_jp_str_load_failed[];
extern char k_gtos_mc_jp_str_replay_data_invalid[];
extern char k_gtos_mc_jp_str_setting_data_invalid[];
extern char k_gtos_mc_jp_str_game_data_invalid[];
extern char k_gtos_mc_jp_str_load_again_confirm[];
extern char k_gtos_mc_jp_str_loading[];
extern char k_gtos_mc_jp_str_load_complete[];
extern char k_gtos_mc_jp_str_cancelled[];
extern char k_gtos_mc_jp_str_checking_card[];
extern char k_gtos_mc_jp_str_do_not_remove_card[];
extern char k_gtos_mc_jp_str_checking_data[];
extern char k_gtos_mc_jp_str_replay_data_error[];
extern char k_gtos_mc_jp_str_setting_data_error[];
extern char k_gtos_mc_jp_str_game_data_error[];
extern char k_gtos_mc_jp_str_recheck_confirm[];
extern char k_gtos_mc_jp_str_setting_data_corrupt[];
extern char k_gtos_mc_jp_str_replay_data_corrupt[];
extern char k_gtos_mc_jp_str_overwrite_as_new_confirm[];
extern char k_gtos_mc_jp_str_deleting_corrupt_data[];
extern char k_gtos_mc_jp_str_deleting[];
extern char k_gtos_mc_jp_str_renaming[];
#include "mc_screen.c"

#if !defined(VERSION_US) && !defined(VERSION_EU)
#include "mc_set_file.inc"

/* File parameters for saving or loading the game data on a memory card. */
#include "mcfile.h"
#include "gt_crt.h"

#if defined(VERSION_US) || defined(VERSION_EU)
char mc_game_data_title[20] = {
    0xa3, 0xc7, 0xa3, 0xd4, 0xa5, 0xb2, 0xa1, 0xbc, 0xa5, 0xe0, 0xa5, 0xc7, 0xa1, 0xbc, 0xa5, 0xbf,
    0x00, 0x00, 0x00, 0x00,
};
#else
#include "gtmain_memcard_data_jp.h"
#endif
extern char g_gtmain_menu_work_area[];

static void mc_prepare_game_data_jp(int is_load, void (*vsync_func)(void), void (*draw_func)(int, int, int, int))
{
    struct mc_file *mc = (struct mc_file *)g_gtmain_mc_screen_state;

    mc->buf = g_gtmain_menu_work_area;
    mc->blocks = 5;
    mc->is_load = is_load;
    mc->mode = 0;
    mc->filename = "BISCPS-10045GT";
    crt_strcpy(mc->title, mc_game_data_title);
    g_gtmain_mc_screen_draw_cb = (int)draw_func;
    g_gtmain_mc_done_callback = (int)vsync_func;
}
#endif

#include "mc_file_prepare.inc"
