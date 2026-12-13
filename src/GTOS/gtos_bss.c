/* Shared menu state; list and controller screens link in different orders. */
#include <sys/types.h>
#include <libcd.h>
#include "bss_layout.h"

struct GtosCarcadePreviewState {
    void *carcade_index;
    unsigned char carcade_index_gap[4];
    CdlFILE carcade_cd_file;
    int carcade_read_state;
    int carcade_base_lba;
    signed char carcade_load_slot;
    signed char carcade_load_part;
    short car_preview_selected;
    signed char car_preview_ready[2];
    short car_preview_stage;
    void *preview_movie_disp_buf;
    void *preview_movie_dec_buf;
    signed char arcade_exit_action;
    signed char arcade_xa_active;
    short carcade_bank_status;
    signed char mc_bg_tint_mode;
    unsigned char mc_bg_tint_mode_gap[3];
};

struct GtosSettingListState {
    unsigned int new_slot_idx;
    void *records_ptr;
    void *menu_entries;
    signed char *entry_flags;
    unsigned char ui_flags;
    signed char delete_mode;
    signed char delete_anim;
    unsigned char delete_anim_gap[5];
    char name_buf[24];
};

struct GtosReplayListState {
    void *list_items;
    short need_sectors;
    signed char alloc_blocks;
    signed char max_blocks;
    signed char list_dirty;
    signed char delete_chord;
    signed char delete_tint;
    signed char normal_mode;
    signed char delete_filter;
    signed char delete_anim;
    short edit_slot;
    int exit_timer;
};

struct GtosPadConfigState {
    unsigned char clear_information_selection;
    unsigned char clear_information_count[3];
    void *pad_cfg_raw_bufs[2];
    unsigned char pad_cfg_dev_kind[2];
    signed char pad_cfg_edit_focus;
    unsigned char negcon_calib_lo;
    unsigned char negcon_calib_hi;
    unsigned char negcon_calib_hi_gap[3];
};

struct GtosMenuState {
#ifdef VERSION_WEST
    int mc_slot_change_active;
    int root_screen_child;
    unsigned char root_transition_timer;
    unsigned char root_returning_flag;
    unsigned char menu_xa_bgm_active;
    unsigned char menu_xa_bgm_gap;
    struct GtosCarcadePreviewState carcade;
    int option_subpage_active;
    struct GtosSettingListState setting_list;
    struct GtosReplayListState replay_list;
    struct GtosPadConfigState pad_cfg;
#else
    struct GtosCarcadePreviewState carcade;
    int root_screen_child;
    unsigned char root_transition_timer;
    unsigned char root_returning_flag;
    unsigned char menu_xa_bgm_active;
    unsigned char menu_xa_bgm_gap;
    int option_subpage_active;
    int mc_slot_change_active;
    struct GtosPadConfigState pad_cfg;
    struct GtosSettingListState setting_list;
    struct GtosReplayListState replay_list;
#endif
};
BSS_ASSERT(sizeof(struct GtosMenuState) == 0xa8);
static struct GtosMenuState s_gtos_low_bss;

asm(
#ifdef VERSION_US
    "\t.globl\tg_gtmain_mc_slot_change_active\ng_gtmain_mc_slot_change_active = s_gtos_low_bss\n"
    "\t.globl\tg_gtos_root_child_screen_eu\ng_gtos_root_child_screen_eu = s_gtos_low_bss + 0x4\n"
    "\t.globl\tg_gtos_root_screen_child\ng_gtos_root_screen_child = g_gtos_root_child_screen_eu\n"
    "\t.globl\tg_gtos_exit_fade_timer_eu\ng_gtos_exit_fade_timer_eu = s_gtos_low_bss + 0x8\n"
    "\t.globl\tg_gtos_root_transition_timer\ng_gtos_root_transition_timer = g_gtos_exit_fade_timer_eu\n"
    "\t.globl\tg_gtos_root_exiting_flag_eu\ng_gtos_root_exiting_flag_eu = s_gtos_low_bss + 0x9\n"
    "\t.globl\tg_gtos_root_returning_flag\ng_gtos_root_returning_flag = g_gtos_root_exiting_flag_eu\n"
    "\t.globl\tg_gtos_menu_xa_bgm_active\ng_gtos_menu_xa_bgm_active = s_gtos_low_bss + 0xa\n"
    "\t.globl\tg_gtos_menu_xa_bgm_active_eu\ng_gtos_menu_xa_bgm_active_eu = g_gtos_menu_xa_bgm_active\n"
    "\t.globl\tg_gtos_option_xa_active\ng_gtos_option_xa_active = g_gtos_menu_xa_bgm_active\n"
    "\t.globl\tg_gtos_carcade_index\ng_gtos_carcade_index = s_gtos_low_bss + 0xc\n"
    "\t.globl\tg_gtos_carcade_cd_file\ng_gtos_carcade_cd_file = s_gtos_low_bss + 0x14\n"
    "\t.globl\tg_gtos_carcade_stream_state_eu\ng_gtos_carcade_stream_state_eu = s_gtos_low_bss + 0x2c\n"
    "\t.globl\tg_gtos_carcade_read_state\ng_gtos_carcade_read_state = g_gtos_carcade_stream_state_eu\n"
    "\t.globl\tg_gtos_carcade_base_lba\ng_gtos_carcade_base_lba = s_gtos_low_bss + 0x30\n"
    "\t.globl\tg_gtos_carcade_stream_slot_eu\ng_gtos_carcade_stream_slot_eu = s_gtos_low_bss + 0x34\n"
    "\t.globl\tg_gtos_carcade_load_slot\ng_gtos_carcade_load_slot = g_gtos_carcade_stream_slot_eu\n"
    "\t.globl\tg_gtos_carcade_stream_substep_eu\ng_gtos_carcade_stream_substep_eu = s_gtos_low_bss + 0x35\n"
    "\t.globl\tg_gtos_carcade_load_part\ng_gtos_carcade_load_part = g_gtos_carcade_stream_substep_eu\n"
    "\t.globl\tg_gtos_car_preview_selected\ng_gtos_car_preview_selected = s_gtos_low_bss + 0x36\n"
    "\t.globl\tg_gtos_car_preview_ready\ng_gtos_car_preview_ready = s_gtos_low_bss + 0x38\n"
    "\t.globl\tg_gtos_car_preview_stage\ng_gtos_car_preview_stage = s_gtos_low_bss + 0x3a\n"
    "\t.globl\tg_gtos_course_movie_disp_buf_eu\ng_gtos_course_movie_disp_buf_eu = s_gtos_low_bss + 0x3c\n"
    "\t.globl\tg_gtos_preview_movie_disp_buf\ng_gtos_preview_movie_disp_buf = g_gtos_course_movie_disp_buf_eu\n"
    "\t.globl\tg_gtos_course_movie_dec_buf_us\ng_gtos_course_movie_dec_buf_us = s_gtos_low_bss + 0x40\n"
    "\t.globl\tg_gtos_course_movie_dec_buf_eu\ng_gtos_course_movie_dec_buf_eu = g_gtos_course_movie_dec_buf_us\n"
    "\t.globl\tg_gtos_arcade_exit_action\ng_gtos_arcade_exit_action = s_gtos_low_bss + 0x44\n"
    "\t.globl\tg_gtos_arcade_xa_active\ng_gtos_arcade_xa_active = s_gtos_low_bss + 0x45\n"
    "\t.globl\tg_gtos_carcade_bank_status\ng_gtos_carcade_bank_status = s_gtos_low_bss + 0x46\n"
    "\t.globl\tg_gtos_mc_bg_tint_mode\ng_gtos_mc_bg_tint_mode = s_gtos_low_bss + 0x48\n"
    "\t.globl\tg_gtos_opt_subpage_edit_mode_us\ng_gtos_opt_subpage_edit_mode_us = s_gtos_low_bss + 0x4c\n"
    "\t.globl\tg_gtos_option_subpage_active\ng_gtos_option_subpage_active = g_gtos_opt_subpage_edit_mode_us\n"
    "\t.globl\tg_gtos_setting_new_slot_idx_us\ng_gtos_setting_new_slot_idx_us = s_gtos_low_bss + 0x50\n"
    "\t.globl\tg_gtos_setting_data_ptr_us\ng_gtos_setting_data_ptr_us = s_gtos_low_bss + 0x54\n"
    "\t.globl\tg_gtos_setting_records_ptr\ng_gtos_setting_records_ptr = g_gtos_setting_data_ptr_us\n"
    "\t.globl\tg_gtos_setting_list_entries_us\ng_gtos_setting_list_entries_us = s_gtos_low_bss + 0x58\n"
    "\t.globl\tg_gtos_setting_compat_flags_us\ng_gtos_setting_compat_flags_us = s_gtos_low_bss + 0x5c\n"
    "\t.globl\tg_gtos_setting_list_ops_us\ng_gtos_setting_list_ops_us = s_gtos_low_bss + 0x60\n"
    "\t.globl\tg_gtos_setting_delete_mode_us\ng_gtos_setting_delete_mode_us = s_gtos_low_bss + 0x61\n"
    "\t.globl\tg_gtos_setting_delete_mode\ng_gtos_setting_delete_mode = g_gtos_setting_delete_mode_us\n"
    "\t.globl\tg_gtos_setting_pending_flag_us\ng_gtos_setting_pending_flag_us = s_gtos_low_bss + 0x62\n"
    "\t.globl\tg_gtos_setting_delete_anim\ng_gtos_setting_delete_anim = g_gtos_setting_pending_flag_us\n"
    "\t.globl\tg_gtos_setting_name_buf\ng_gtos_setting_name_buf = s_gtos_low_bss + 0x68\n"
    "\t.globl\tg_gtos_opt_flags_or_replay_entries\ng_gtos_opt_flags_or_replay_entries = s_gtos_low_bss + 0x80\n"
    "\t.globl\tg_gtos_replay_list_items\ng_gtos_replay_list_items = g_gtos_opt_flags_or_replay_entries\n"
    "\t.globl\tg_gtos_replay_need_sectors\ng_gtos_replay_need_sectors = s_gtos_low_bss + 0x84\n"
    "\t.globl\tg_gtos_replay_selected_blocks_eu\ng_gtos_replay_selected_blocks_eu = s_gtos_low_bss + 0x86\n"
    "\t.globl\tg_gtos_replay_alloc_blocks\ng_gtos_replay_alloc_blocks = g_gtos_replay_selected_blocks_eu\n"
    "\t.globl\tg_gtmain_eu_mc_replay_max_blocks\ng_gtmain_eu_mc_replay_max_blocks = s_gtos_low_bss + 0x87\n"
    "\t.globl\tg_gtos_replay_max_blocks\ng_gtos_replay_max_blocks = g_gtmain_eu_mc_replay_max_blocks\n"
    "\t.globl\tg_gtos_replay_has_new_slot_us\ng_gtos_replay_has_new_slot_us = s_gtos_low_bss + 0x88\n"
    "\t.globl\tg_gtos_replay_list_dirty\ng_gtos_replay_list_dirty = g_gtos_replay_has_new_slot_us\n"
    "\t.globl\tg_gtos_replay_delete_mode_us\ng_gtos_replay_delete_mode_us = s_gtos_low_bss + 0x89\n"
    "\t.globl\tg_gtos_replay_delete_chord\ng_gtos_replay_delete_chord = g_gtos_replay_delete_mode_us\n"
    "\t.globl\tg_gtos_replay_delete_tint_us\ng_gtos_replay_delete_tint_us = s_gtos_low_bss + 0x8a\n"
    "\t.globl\tg_gtos_replay_delete_tint\ng_gtos_replay_delete_tint = g_gtos_replay_delete_tint_us\n"
    "\t.globl\tg_gtos_replay_delete_confirm_us\ng_gtos_replay_delete_confirm_us = s_gtos_low_bss + 0x8b\n"
    "\t.globl\tg_gtos_replay_normal_mode\ng_gtos_replay_normal_mode = g_gtos_replay_delete_confirm_us\n"
    "\t.globl\tg_gtos_replay_dim_ineligible_us\ng_gtos_replay_dim_ineligible_us = s_gtos_low_bss + 0x8c\n"
    "\t.globl\tg_gtos_replay_delete_filter\ng_gtos_replay_delete_filter = g_gtos_replay_dim_ineligible_us\n"
    "\t.globl\tg_gtos_replay_delete_anim_us\ng_gtos_replay_delete_anim_us = s_gtos_low_bss + 0x8d\n"
    "\t.globl\tg_gtos_replay_delete_anim\ng_gtos_replay_delete_anim = g_gtos_replay_delete_anim_us\n"
    "\t.globl\tg_gtos_replay_selected_slot_us\ng_gtos_replay_selected_slot_us = s_gtos_low_bss + 0x8e\n"
    "\t.globl\tg_gtos_replay_edit_slot\ng_gtos_replay_edit_slot = g_gtos_replay_selected_slot_us\n"
    "\t.globl\tg_gtos_fade_delay_timer_eu\ng_gtos_fade_delay_timer_eu = s_gtos_low_bss + 0x90\n"
    "\t.globl\tg_gtos_replay_exit_timer\ng_gtos_replay_exit_timer = g_gtos_fade_delay_timer_eu\n"
    "\t.globl\tclear_information_selection\nclear_information_selection = s_gtos_low_bss + 0x94\n"
    "\t.globl\tclear_information_count\nclear_information_count = s_gtos_low_bss + 0x95\n"
    "\t.globl\tg_gtos_pad_cfg_raw_bufs\ng_gtos_pad_cfg_raw_bufs = s_gtos_low_bss + 0x98\n"
    "\t.globl\tg_gtos_pad_cfg_dev_kind\ng_gtos_pad_cfg_dev_kind = s_gtos_low_bss + 0xa0\n"
    "\t.globl\tg_gtos_pad_cfg_edit_focus\ng_gtos_pad_cfg_edit_focus = s_gtos_low_bss + 0xa2\n"
    "\t.globl\tg_gtos_negcon_calib_lo\ng_gtos_negcon_calib_lo = s_gtos_low_bss + 0xa3\n"
    "\t.globl\tg_gtos_negcon_calib_hi\ng_gtos_negcon_calib_hi = s_gtos_low_bss + 0xa4\n"
#elif defined(VERSION_EU)
    "\t.globl\tg_gtos_mc_dirty_flag_eu\ng_gtos_mc_dirty_flag_eu = s_gtos_low_bss\n"
    "\t.globl\tg_gtmain_mc_slot_change_active\ng_gtmain_mc_slot_change_active = g_gtos_mc_dirty_flag_eu\n"
    "\t.globl\tg_gtos_root_child_screen_eu\ng_gtos_root_child_screen_eu = s_gtos_low_bss + 0x4\n"
    "\t.globl\tg_gtos_root_screen_child\ng_gtos_root_screen_child = g_gtos_root_child_screen_eu\n"
    "\t.globl\tg_gtos_exit_fade_timer_eu\ng_gtos_exit_fade_timer_eu = s_gtos_low_bss + 0x8\n"
    "\t.globl\tg_gtos_root_transition_timer\ng_gtos_root_transition_timer = g_gtos_exit_fade_timer_eu\n"
    "\t.globl\tg_gtos_root_exiting_flag_eu\ng_gtos_root_exiting_flag_eu = s_gtos_low_bss + 0x9\n"
    "\t.globl\tg_gtos_root_returning_flag\ng_gtos_root_returning_flag = g_gtos_root_exiting_flag_eu\n"
    "\t.globl\tg_gtos_menu_xa_bgm_active\ng_gtos_menu_xa_bgm_active = s_gtos_low_bss + 0xa\n"
    "\t.globl\tg_gtos_menu_xa_bgm_active_eu\ng_gtos_menu_xa_bgm_active_eu = g_gtos_menu_xa_bgm_active\n"
    "\t.globl\tg_gtos_option_xa_active\ng_gtos_option_xa_active = g_gtos_menu_xa_bgm_active\n"
    "\t.globl\tg_gtos_carcade_index\ng_gtos_carcade_index = s_gtos_low_bss + 0xc\n"
    "\t.globl\tg_gtos_carcade_cd_file\ng_gtos_carcade_cd_file = s_gtos_low_bss + 0x14\n"
    "\t.globl\tg_gtos_carcade_stream_state_eu\ng_gtos_carcade_stream_state_eu = s_gtos_low_bss + 0x2c\n"
    "\t.globl\tg_gtos_carcade_read_state\ng_gtos_carcade_read_state = g_gtos_carcade_stream_state_eu\n"
    "\t.globl\tg_gtos_carcade_base_lba\ng_gtos_carcade_base_lba = s_gtos_low_bss + 0x30\n"
    "\t.globl\tg_gtos_carcade_stream_slot_eu\ng_gtos_carcade_stream_slot_eu = s_gtos_low_bss + 0x34\n"
    "\t.globl\tg_gtos_carcade_load_slot\ng_gtos_carcade_load_slot = g_gtos_carcade_stream_slot_eu\n"
    "\t.globl\tg_gtos_carcade_stream_substep_eu\ng_gtos_carcade_stream_substep_eu = s_gtos_low_bss + 0x35\n"
    "\t.globl\tg_gtos_carcade_load_part\ng_gtos_carcade_load_part = g_gtos_carcade_stream_substep_eu\n"
    "\t.globl\tg_gtos_car_preview_selected\ng_gtos_car_preview_selected = s_gtos_low_bss + 0x36\n"
    "\t.globl\tg_gtos_car_preview_ready\ng_gtos_car_preview_ready = s_gtos_low_bss + 0x38\n"
    "\t.globl\tg_gtos_car_preview_stage\ng_gtos_car_preview_stage = s_gtos_low_bss + 0x3a\n"
    "\t.globl\tg_gtos_course_movie_disp_buf_eu\ng_gtos_course_movie_disp_buf_eu = s_gtos_low_bss + 0x3c\n"
    "\t.globl\tg_gtos_preview_movie_disp_buf\ng_gtos_preview_movie_disp_buf = g_gtos_course_movie_disp_buf_eu\n"
    "\t.globl\tg_gtos_course_movie_dec_buf_eu\ng_gtos_course_movie_dec_buf_eu = s_gtos_low_bss + 0x40\n"
    "\t.globl\tg_gtos_preview_movie_dec_buf\ng_gtos_preview_movie_dec_buf = g_gtos_course_movie_dec_buf_eu\n"
    "\t.globl\tg_gtos_arcade_exit_action\ng_gtos_arcade_exit_action = s_gtos_low_bss + 0x44\n"
    "\t.globl\tg_gtos_arcade_xa_active\ng_gtos_arcade_xa_active = s_gtos_low_bss + 0x45\n"
    "\t.globl\tg_gtos_carcade_bank_status\ng_gtos_carcade_bank_status = s_gtos_low_bss + 0x46\n"
    "\t.globl\tg_gtos_mc_bg_tint_mode\ng_gtos_mc_bg_tint_mode = s_gtos_low_bss + 0x48\n"
    "\t.globl\tg_gtos_opt_subpage_edit_mode_eu\ng_gtos_opt_subpage_edit_mode_eu = s_gtos_low_bss + 0x4c\n"
    "\t.globl\tg_gtos_option_subpage_active\ng_gtos_option_subpage_active = g_gtos_opt_subpage_edit_mode_eu\n"
    "\t.globl\tg_gtos_setting_new_slot_idx_eu\ng_gtos_setting_new_slot_idx_eu = s_gtos_low_bss + 0x50\n"
    "\t.globl\tg_gtos_setting_data_ptr_eu\ng_gtos_setting_data_ptr_eu = s_gtos_low_bss + 0x54\n"
    "\t.globl\tg_gtos_setting_records_ptr\ng_gtos_setting_records_ptr = g_gtos_setting_data_ptr_eu\n"
    "\t.globl\tg_gtos_setting_list_entries_eu\ng_gtos_setting_list_entries_eu = s_gtos_low_bss + 0x58\n"
    "\t.globl\tg_gtos_setting_compat_flags_eu\ng_gtos_setting_compat_flags_eu = s_gtos_low_bss + 0x5c\n"
    "\t.globl\tg_gtos_setting_list_ops_eu\ng_gtos_setting_list_ops_eu = s_gtos_low_bss + 0x60\n"
    "\t.globl\tg_gtos_setting_delete_mode_eu\ng_gtos_setting_delete_mode_eu = s_gtos_low_bss + 0x61\n"
    "\t.globl\tg_gtos_setting_delete_mode\ng_gtos_setting_delete_mode = g_gtos_setting_delete_mode_eu\n"
    "\t.globl\tg_gtos_setting_pending_flag_eu\ng_gtos_setting_pending_flag_eu = s_gtos_low_bss + 0x62\n"
    "\t.globl\tg_gtos_setting_delete_anim\ng_gtos_setting_delete_anim = g_gtos_setting_pending_flag_eu\n"
    "\t.globl\tg_gtos_setting_name_buf\ng_gtos_setting_name_buf = s_gtos_low_bss + 0x68\n"
    "\t.globl\tg_gtos_replay_list_entries_eu\ng_gtos_replay_list_entries_eu = s_gtos_low_bss + 0x80\n"
    "\t.globl\tg_gtos_replay_list_items\ng_gtos_replay_list_items = g_gtos_replay_list_entries_eu\n"
    "\t.globl\tg_gtos_replay_required_blocks_eu\ng_gtos_replay_required_blocks_eu = s_gtos_low_bss + 0x84\n"
    "\t.globl\tg_gtos_replay_need_sectors\ng_gtos_replay_need_sectors = g_gtos_replay_required_blocks_eu\n"
    "\t.globl\tg_gtos_replay_selected_blocks_eu\ng_gtos_replay_selected_blocks_eu = s_gtos_low_bss + 0x86\n"
    "\t.globl\tg_gtos_replay_alloc_blocks\ng_gtos_replay_alloc_blocks = g_gtos_replay_selected_blocks_eu\n"
    "\t.globl\tg_gtmain_eu_mc_replay_max_blocks\ng_gtmain_eu_mc_replay_max_blocks = s_gtos_low_bss + 0x87\n"
    "\t.globl\tg_gtos_replay_max_blocks\ng_gtos_replay_max_blocks = g_gtmain_eu_mc_replay_max_blocks\n"
    "\t.globl\tg_gtos_replay_has_new_slot_eu\ng_gtos_replay_has_new_slot_eu = s_gtos_low_bss + 0x88\n"
    "\t.globl\tg_gtos_replay_list_dirty\ng_gtos_replay_list_dirty = g_gtos_replay_has_new_slot_eu\n"
    "\t.globl\tg_gtos_replay_delete_mode_eu\ng_gtos_replay_delete_mode_eu = s_gtos_low_bss + 0x89\n"
    "\t.globl\tg_gtos_replay_delete_chord\ng_gtos_replay_delete_chord = g_gtos_replay_delete_mode_eu\n"
    "\t.globl\tg_gtos_replay_delete_tint_eu\ng_gtos_replay_delete_tint_eu = s_gtos_low_bss + 0x8a\n"
    "\t.globl\tg_gtos_replay_delete_tint\ng_gtos_replay_delete_tint = g_gtos_replay_delete_tint_eu\n"
    "\t.globl\tg_gtos_replay_delete_confirm_eu\ng_gtos_replay_delete_confirm_eu = s_gtos_low_bss + 0x8b\n"
    "\t.globl\tg_gtos_replay_normal_mode\ng_gtos_replay_normal_mode = g_gtos_replay_delete_confirm_eu\n"
    "\t.globl\tg_gtos_replay_dim_ineligible_eu\ng_gtos_replay_dim_ineligible_eu = s_gtos_low_bss + 0x8c\n"
    "\t.globl\tg_gtos_replay_delete_filter\ng_gtos_replay_delete_filter = g_gtos_replay_dim_ineligible_eu\n"
    "\t.globl\tg_gtos_replay_delete_anim_eu\ng_gtos_replay_delete_anim_eu = s_gtos_low_bss + 0x8d\n"
    "\t.globl\tg_gtos_replay_delete_anim\ng_gtos_replay_delete_anim = g_gtos_replay_delete_anim_eu\n"
    "\t.globl\tg_gtos_replay_selected_slot_eu\ng_gtos_replay_selected_slot_eu = s_gtos_low_bss + 0x8e\n"
    "\t.globl\tg_gtos_replay_edit_slot\ng_gtos_replay_edit_slot = g_gtos_replay_selected_slot_eu\n"
    "\t.globl\tg_gtos_fade_delay_timer_eu\ng_gtos_fade_delay_timer_eu = s_gtos_low_bss + 0x90\n"
    "\t.globl\tg_gtos_replay_exit_timer\ng_gtos_replay_exit_timer = g_gtos_fade_delay_timer_eu\n"
    "\t.globl\tclear_information_selection\nclear_information_selection = s_gtos_low_bss + 0x94\n"
    "\t.globl\tclear_information_count\nclear_information_count = s_gtos_low_bss + 0x95\n"
    "\t.globl\tg_gtos_pad_cfg_raw_bufs\ng_gtos_pad_cfg_raw_bufs = s_gtos_low_bss + 0x98\n"
    "\t.globl\tg_gtos_pad_cfg_dev_kind\ng_gtos_pad_cfg_dev_kind = s_gtos_low_bss + 0xa0\n"
    "\t.globl\tg_gtos_pad_cfg_edit_focus\ng_gtos_pad_cfg_edit_focus = s_gtos_low_bss + 0xa2\n"
    "\t.globl\tg_gtos_negcon_calib_lo\ng_gtos_negcon_calib_lo = s_gtos_low_bss + 0xa3\n"
    "\t.globl\tg_gtos_negcon_calib_hi\ng_gtos_negcon_calib_hi = s_gtos_low_bss + 0xa4\n"
#else
    "\t.globl\tg_gtos_carcade_index\ng_gtos_carcade_index = s_gtos_low_bss\n"
    "\t.globl\tg_gtos_carcade_cd_file\ng_gtos_carcade_cd_file = s_gtos_low_bss + 0x8\n"
    "\t.globl\tg_gtos_carcade_stream_state_eu\ng_gtos_carcade_stream_state_eu = s_gtos_low_bss + 0x20\n"
    "\t.globl\tg_gtos_carcade_read_state\ng_gtos_carcade_read_state = g_gtos_carcade_stream_state_eu\n"
    "\t.globl\tg_gtos_carcade_base_lba\ng_gtos_carcade_base_lba = s_gtos_low_bss + 0x24\n"
    "\t.globl\tg_gtos_carcade_stream_slot_eu\ng_gtos_carcade_stream_slot_eu = s_gtos_low_bss + 0x28\n"
    "\t.globl\tg_gtos_carcade_load_slot\ng_gtos_carcade_load_slot = g_gtos_carcade_stream_slot_eu\n"
    "\t.globl\tg_gtos_carcade_stream_substep_eu\ng_gtos_carcade_stream_substep_eu = s_gtos_low_bss + 0x29\n"
    "\t.globl\tg_gtos_carcade_load_part\ng_gtos_carcade_load_part = g_gtos_carcade_stream_substep_eu\n"
    "\t.globl\tg_gtos_car_preview_selected\ng_gtos_car_preview_selected = s_gtos_low_bss + 0x2a\n"
    "\t.globl\tg_gtos_car_preview_ready\ng_gtos_car_preview_ready = s_gtos_low_bss + 0x2c\n"
    "\t.globl\tg_gtos_car_preview_stage\ng_gtos_car_preview_stage = s_gtos_low_bss + 0x2e\n"
    "\t.globl\tg_gtos_course_movie_disp_buf_eu\ng_gtos_course_movie_disp_buf_eu = s_gtos_low_bss + 0x30\n"
    "\t.globl\tg_gtos_preview_movie_disp_buf\ng_gtos_preview_movie_disp_buf = g_gtos_course_movie_disp_buf_eu\n"
    "\t.globl\tg_gtos_course_movie_dec_buf_eu\ng_gtos_course_movie_dec_buf_eu = s_gtos_low_bss + 0x34\n"
    "\t.globl\tg_gtos_preview_movie_dec_buf\ng_gtos_preview_movie_dec_buf = g_gtos_course_movie_dec_buf_eu\n"
    "\t.globl\tg_gtos_arcade_exit_action\ng_gtos_arcade_exit_action = s_gtos_low_bss + 0x38\n"
    "\t.globl\tg_gtos_arcade_xa_active\ng_gtos_arcade_xa_active = s_gtos_low_bss + 0x39\n"
    "\t.globl\tg_gtos_carcade_bank_status\ng_gtos_carcade_bank_status = s_gtos_low_bss + 0x3a\n"
    "\t.globl\tg_gtos_mc_bg_tint_mode\ng_gtos_mc_bg_tint_mode = s_gtos_low_bss + 0x3c\n"
    "\t.globl\tg_gtos_root_child_screen_eu\ng_gtos_root_child_screen_eu = s_gtos_low_bss + 0x40\n"
    "\t.globl\tg_gtos_root_screen_child\ng_gtos_root_screen_child = g_gtos_root_child_screen_eu\n"
    "\t.globl\tg_gtos_exit_fade_timer_eu\ng_gtos_exit_fade_timer_eu = s_gtos_low_bss + 0x44\n"
    "\t.globl\tg_gtos_root_transition_timer\ng_gtos_root_transition_timer = g_gtos_exit_fade_timer_eu\n"
    "\t.globl\tg_gtos_root_exiting_flag_eu\ng_gtos_root_exiting_flag_eu = s_gtos_low_bss + 0x45\n"
    "\t.globl\tg_gtos_root_returning_flag\ng_gtos_root_returning_flag = g_gtos_root_exiting_flag_eu\n"
    "\t.globl\tg_gtos_menu_xa_bgm_active\ng_gtos_menu_xa_bgm_active = s_gtos_low_bss + 0x46\n"
    "\t.globl\tg_gtos_menu_xa_bgm_active_eu\ng_gtos_menu_xa_bgm_active_eu = g_gtos_menu_xa_bgm_active\n"
    "\t.globl\tg_gtos_option_xa_active\ng_gtos_option_xa_active = g_gtos_menu_xa_bgm_active\n"
    "\t.globl\tg_gtos_option_subpage_active\ng_gtos_option_subpage_active = s_gtos_low_bss + 0x48\n"
    "\t.globl\tg_gtmain_mc_slot_change_active\ng_gtmain_mc_slot_change_active = s_gtos_low_bss + 0x4c\n"
    "\t.globl\tclear_information_selection\nclear_information_selection = s_gtos_low_bss + 0x50\n"
    "\t.globl\tclear_information_count\nclear_information_count = s_gtos_low_bss + 0x51\n"
    "\t.globl\tg_gtos_pad_cfg_raw_bufs\ng_gtos_pad_cfg_raw_bufs = s_gtos_low_bss + 0x54\n"
    "\t.globl\tg_gtos_pad_cfg_dev_kind\ng_gtos_pad_cfg_dev_kind = s_gtos_low_bss + 0x5c\n"
    "\t.globl\tg_gtos_pad_cfg_edit_focus\ng_gtos_pad_cfg_edit_focus = s_gtos_low_bss + 0x5e\n"
    "\t.globl\tg_gtos_negcon_calib_lo\ng_gtos_negcon_calib_lo = s_gtos_low_bss + 0x5f\n"
    "\t.globl\tg_gtos_negcon_calib_hi\ng_gtos_negcon_calib_hi = s_gtos_low_bss + 0x60\n"
    "\t.globl\tg_gtos_setting_new_slot_idx\ng_gtos_setting_new_slot_idx = s_gtos_low_bss + 0x64\n"
    "\t.globl\tg_gtos_setting_records_ptr\ng_gtos_setting_records_ptr = s_gtos_low_bss + 0x68\n"
    "\t.globl\tg_gtos_setting_menu_entries\ng_gtos_setting_menu_entries = s_gtos_low_bss + 0x6c\n"
    "\t.globl\tg_gtos_setting_entry_flags\ng_gtos_setting_entry_flags = s_gtos_low_bss + 0x70\n"
    "\t.globl\tg_gtos_setting_ui_flags\ng_gtos_setting_ui_flags = s_gtos_low_bss + 0x74\n"
    "\t.globl\tg_gtos_setting_delete_mode\ng_gtos_setting_delete_mode = s_gtos_low_bss + 0x75\n"
    "\t.globl\tg_gtos_setting_delete_anim\ng_gtos_setting_delete_anim = s_gtos_low_bss + 0x76\n"
    "\t.globl\tg_gtos_setting_name_buf\ng_gtos_setting_name_buf = s_gtos_low_bss + 0x7c\n"
    "\t.globl\tg_gtos_replay_list_items\ng_gtos_replay_list_items = s_gtos_low_bss + 0x94\n"
    "\t.globl\tg_gtos_replay_need_sectors\ng_gtos_replay_need_sectors = s_gtos_low_bss + 0x98\n"
    "\t.globl\tg_gtos_replay_alloc_blocks\ng_gtos_replay_alloc_blocks = s_gtos_low_bss + 0x9a\n"
    "\t.globl\tg_gtos_replay_max_blocks\ng_gtos_replay_max_blocks = s_gtos_low_bss + 0x9b\n"
    "\t.globl\tg_gtos_replay_list_dirty\ng_gtos_replay_list_dirty = s_gtos_low_bss + 0x9c\n"
    "\t.globl\tg_gtos_replay_delete_chord\ng_gtos_replay_delete_chord = s_gtos_low_bss + 0x9d\n"
    "\t.globl\tg_gtos_replay_delete_tint\ng_gtos_replay_delete_tint = s_gtos_low_bss + 0x9e\n"
    "\t.globl\tg_gtos_replay_normal_mode\ng_gtos_replay_normal_mode = s_gtos_low_bss + 0x9f\n"
    "\t.globl\tg_gtos_replay_delete_filter\ng_gtos_replay_delete_filter = s_gtos_low_bss + 0xa0\n"
    "\t.globl\tg_gtos_replay_delete_anim\ng_gtos_replay_delete_anim = s_gtos_low_bss + 0xa1\n"
    "\t.globl\tg_gtos_replay_edit_slot\ng_gtos_replay_edit_slot = s_gtos_low_bss + 0xa2\n"
    "\t.globl\tg_gtos_fade_delay_timer_eu\ng_gtos_fade_delay_timer_eu = s_gtos_low_bss + 0xa4\n"
    "\t.globl\tg_gtos_replay_exit_timer\ng_gtos_replay_exit_timer = g_gtos_fade_delay_timer_eu\n"
#endif
);
