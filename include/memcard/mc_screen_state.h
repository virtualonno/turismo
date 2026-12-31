#ifndef MC_SCREEN_STATE_H
#define MC_SCREEN_STATE_H

#include "gt_config.h"

/* State used by the shared memory-card screen and its program-specific entry points. */
extern char g_gtmain_menu_work_area[];
extern char g_gtmain_mc_slot_change_active;
extern char g_gtos_gpu_pkt_pool1[];
extern char k_gtmain_mc_load_game_label[];
extern char k_gtmain_mc_save_game_label[];
extern char k_gtmain_mc_files_free_fmt[];
extern char k_gtmain_eu_mc_overwrite_txt[];
extern char k_gtmain_eu_mc_new_file_txt[];
extern char k_gtmain_eu_mc_cancel_txt[];
extern char g_rpl_mc_str_1[];
extern char g_rpl_mc_str_2[];
extern char g_rpl_mc_str_3[];
extern char g_rpl_mc_str_4[];
extern char g_rpl_mc_str_5[];
extern char g_rpl_mc_str_8[];
extern char g_gtos_setting_delete_mode;
extern char g_gtos_setting_delete_mode_us;
extern char g_gtos_setting_delete_mode_eu;
extern short g_gtmain_replay_need_sectors;
extern const char ellipsis_text[];
extern struct GTScreenDescriptor g_gtos_mc_screen_desc;
extern struct GTScreenDescriptor memcard_screen;
extern struct MemoryCardState g_gtos_mc_op_ctx;
extern struct MenuContext *g_gtos_active_menu_ctx;
extern struct GTScreenDescriptor k_gtos_replay_launch_screen_desc;

char *name_input_buffer(void);
int replay_name_input(unsigned short *buttons);

#if GT_LOCALE_WEST
#define MC_DRAW_NOTICE_PARAMS unsigned int *ot, int x, int y, unsigned char *text, int fade
#define MC_DRAW_TWO_LINE_NOTICE_PARAMS unsigned int *ot, int x, int y, unsigned char *first, unsigned char *second, int fade
#else
#define MC_DRAW_NOTICE_PARAMS unsigned int *ot, int x, int y, unsigned char *text
#define MC_DRAW_TWO_LINE_NOTICE_PARAMS unsigned int *ot, int x, int y, unsigned char *first, unsigned char *second
#endif
extern void mc_draw_notice(MC_DRAW_NOTICE_PARAMS);
extern void mc_draw_two_line_notice(MC_DRAW_TWO_LINE_NOTICE_PARAMS);


extern int g_gtmain_mc_done_callback;
extern int g_gtmain_mc_screen_draw_cb;
extern char k_gtmain_mc_load_setting_title[];
extern char k_gtmain_eu_mc_exit_label[];
extern char k_gtmain_eu_mc_new_file_label[];
extern char k_gtmain_mc_delete_replay_title[];
extern char k_gtmain_mc_edit_replay_title[];
extern char k_gtos_mc_title_load_ghost_jp[];
extern char k_gtos_mc_title_load_replay_jp[];
extern char k_gtos_mc_title_save_replay_jp[];

struct SettingEntry;
struct ScrollMenuItem;
extern int g_gtmain_mc_prompt_active_flag;
extern char g_gtmain_mc_screen_state[] __attribute__((aligned(4)));
extern char k_gtmain_mc_other_car_file_txt[];
extern char k_gtmain_mc_missing_parts_txt[];
extern char k_gtmain_mc_can_load_txt[];
extern char k_gtmain_mc_delete_txt[];
extern signed char g_gtos_setting_delete_anim;
extern struct SettingEntry *g_gtos_setting_records_ptr;
extern char k_gtmain_empty_text_label[];
extern char k_gtmain_mc_slot_number_fmt[];
extern struct ScrollMenuItem *g_gtos_setting_menu_entries;
extern struct ScrollMenuItem *g_gtos_setting_list_entries_us;
extern struct ScrollMenuItem *g_gtos_setting_list_entries_eu;
extern signed char *g_gtos_setting_entry_flags;
extern signed char *g_gtos_setting_compat_flags_us;
extern signed char *g_gtos_setting_compat_flags_eu;
extern char g_gtos_setting_ui_flags[3];
extern char g_gtos_setting_list_ops_us[3];
extern char g_gtos_setting_list_ops_eu[3];
extern unsigned short g_gtos_setting_new_slot_idx;
extern unsigned short g_gtos_setting_new_slot_idx_us;
extern unsigned short g_gtos_setting_new_slot_idx_eu;
extern struct SettingEntry *g_gtos_setting_data_ptr_us;
extern struct SettingEntry *g_gtos_setting_data_ptr_eu;
extern signed char g_gtos_setting_pending_flag_us;
extern signed char g_gtos_setting_pending_flag_eu;
extern char k_gtmain_mc_delete_setting_title[];
extern char k_gtmain_mc_save_setting_title[];

#endif
