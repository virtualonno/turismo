#ifndef MC_SCREEN_STATE_H
#define MC_SCREEN_STATE_H

/* State used by the shared memory-card screen and its program-specific entry points. */
extern char g_gtmain_menu_work_area[];
extern char g_gtmain_mc_slot_change_active;
extern char g_gtos_gpu_pkt_pool1[];
extern char g_gtos_mc_screen_mode_id[];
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
extern void *g_gtos_mc_screen_title_ptr[];
extern void *k_gtos_replay_launch_screen_desc[];

char *name_input_buffer(void);
int replay_name_input(unsigned short *buttons);

#endif
