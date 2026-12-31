/* Race engine core state storage. */
#include "gt_config.h"

#if GT_LOCALE_US
static unsigned char s_gtmain_bss_us_origin[0x14];
static unsigned char g_gtmain_main_vsync_node[0x4];
static unsigned char s_seg_0_1[0x4];
static unsigned char g_gtmain_camera_event_frac_q12[0x4];
static unsigned char g_gtmain_is_single_race_flag[0x4];
static unsigned char g_gtmain_carinf_lookup_buf[0x4];
static unsigned char s_seg_3_1[0x4];
static unsigned char g_gtmain_lic_desc_ptrs[0x4];
static unsigned char s_seg_4_1[0x6c];
static unsigned char g_gtmain_scenario_setup_ptr[0x4];
static unsigned char g_gtmain_pause_menu_box[0x8];
static unsigned char g_gtmain_recorded_lap_count[0x8];
static unsigned char g_gtmain_lap_time_text_buf[0x10];
static unsigned char gap_text[0x10];
static unsigned char g_gtmain_flare_alloc_bitmap[0x10];
static unsigned char g_gtmain_flare_pool[0x1000];
static unsigned char g_gtmain_tex_slot_array_ptr[0x4];
static unsigned char g_gtmain_tex_slot_count[0x4];
static unsigned char g_gtmain_car_engine_inst_ptrs[0x4];
static unsigned char g_gtmain_car_engine_inst_ptr_1[0x4];
static unsigned char s_seg_15_1[0x8];
static unsigned char g_gtmain_common_inst_bank_hdr[0x1c];
static unsigned char g_gtmain_sfx_entry_table[0x4];
static unsigned char s_seg_17_1[0x4e0];
static unsigned char g_gtmain_car_engine_inst_buf[0x400];
static unsigned char g_gtmain_car_engine_loaded_ids[0x8];
static unsigned char g_gtmain_next_menu_screen_ptr[0x4];
static unsigned char g_gtmain_menu_transition_timer;
static unsigned char g_gtmain_menu_transition_phase;
static unsigned char g_gtmain_us_xa_poll_state[0x2];
static unsigned char machine_get_state[0x4];
static unsigned char g_gtmain_mc_prompt_active_flag[0x4];
static unsigned char g_gtmain_tune_submenu_state;
static unsigned char g_gtmain_tune_part_preview_style;
static unsigned char s_seg_27_1[0x2];
static unsigned char g_gtmain_tune_help_text_ptr[0x4];
static unsigned char g_gtmain_tune_part_desc_ptrs[0x8];
static unsigned char g_gtmain_tune_part_rows[0x60];
static unsigned char g_gtmain_us_tune_category_idx;
static unsigned char g_gtmain_tune_setup_tab_index;
static unsigned char g_gtmain_tune_mc_reload_pending[0x2];
static unsigned char s_seg_33_1[0x4];
static unsigned char g_gtos_setting_new_slot_idx_us[0x4];
static unsigned char g_gtos_setting_records_ptr[0x4];
static unsigned char g_gtos_setting_list_entries_us[0x4];
static unsigned char g_gtos_setting_compat_flags_us[0x4];
static unsigned char g_gtos_setting_list_ops_us;
static unsigned char g_gtos_setting_delete_mode;
static unsigned char g_gtos_setting_delete_anim[0x2];
static unsigned char s_seg_40_1[0x4];
static unsigned char g_gtmain_setting_name_input_buf[0x18];
static unsigned char g_gtmain_replay_list_items_ptr[0x4];
static unsigned char g_gtmain_replay_need_sectors[0x2];
static unsigned char g_gtmain_replay_folder_blocks;
static unsigned char g_gtmain_eu_mc_replay_max_blocks;
static unsigned char g_gtmain_replay_title_edited_flag;
static unsigned char g_gtmain_replay_list_delete_active;
static unsigned char g_gtmain_replay_list_delete_pulse;
static unsigned char g_gtmain_replay_list_normal_select;
static unsigned char g_gtmain_replay_list_dim_slots;
static unsigned char g_gtmain_replay_list_delete_timer;
static unsigned char g_gtmain_replay_list_selected_idx[0x2];
static unsigned char g_gtmain_tuning_transition_timer[0x4];
static unsigned char g_gtmain_gap_sector_times[0x4];
static unsigned char s_seg_54_1[0xbc];
static unsigned char g_gtmain_gap_sector_lap_prio[0x4];
static unsigned char s_seg_55_1[0x1c];
static unsigned char g_gtmain_gap_sector_write_cnt[0x4];
static unsigned char s_seg_56_1[0x1c];
static unsigned char g_gtmain_gap_sector_read_idx[0x4];
static unsigned char s_seg_57_1[0x1c];
static unsigned char g_gtmain_gap_sector_car_ids[0x4];
static unsigned char s_seg_58_1[0xbc];
static unsigned char g_cd_ring_ptrs[0x4];
static unsigned char g_cd_ring_cur_dst[0x4];
static unsigned char g_cd_ring_write_idx[0x4];
static unsigned char g_cd_ring_queued_cnt[0x4];
static unsigned char g_cd_ring_rem_sectors[0x4];
static unsigned char g_gtmain_carinf_filename_buf[0x10];
static unsigned char g_gtmain_mc_open_fd[0x4];
static unsigned char g_gtmain_sprintf_cursor[0x4];
static unsigned char g_sound_voice_state;
static unsigned char g_sound_reverb_active;
static unsigned char g_sound_reverb_dirty[0x2];
static unsigned char s_seg_69_1[0x4];
static unsigned char g_sound_voices[0x3c8];
static unsigned char g_seq_state[0x4];
static unsigned char g_seq_tick_rate[0x4];
static unsigned char s_seg_72_1[0x2d8];

asm(
    "\t.globl\tg_gtmain_main_vsync_node\n"
    "\t.globl\tg_gtmain_camera_event_frac_q12\n"
    "\t.globl\tg_gtmain_is_single_race_flag\n"
    "\t.globl\tg_gtmain_carinf_lookup_buf\n"
    "\t.globl\tg_gtmain_lic_desc_ptrs\n"
    "\t.globl\tg_gtmain_scenario_setup_ptr\n"
    "\t.globl\tg_gtmain_pause_menu_box\n"
    "\t.globl\tg_gtmain_recorded_lap_count\n"
    "\t.globl\tg_gtmain_lap_time_text_buf\n"
    "\t.globl\tgap_text\n"
    "\t.globl\tg_gtmain_flare_alloc_bitmap\n"
    "\t.globl\tg_gtmain_flare_pool\n"
    "\t.globl\tg_gtmain_tex_slot_array_ptr\n"
    "\t.globl\tg_gtmain_tex_slot_count\n"
    "\t.globl\tg_gtmain_car_engine_inst_ptrs\n"
    "\t.globl\tg_gtmain_car_engine_inst_ptr_1\n"
    "\t.globl\tg_gtmain_common_inst_bank_hdr\n"
    "\t.globl\tg_gtmain_sfx_entry_table\n"
    "\t.globl\tg_gtmain_car_engine_inst_buf\n"
    "\t.globl\tg_gtmain_car_engine_loaded_ids\n"
    "\t.globl\tg_gtmain_next_menu_screen_ptr\n"
    "\t.globl\tg_gtmain_menu_transition_timer\n"
    "\t.globl\tg_gtmain_menu_transition_phase\n"
    "\t.globl\tg_gtmain_us_xa_poll_state\n"
    "\t.globl\tg_gtmain_menu_xa_bgm_active\ng_gtmain_menu_xa_bgm_active = g_gtmain_us_xa_poll_state\n"
    "\t.globl\tmachine_get_state\n"
    "\t.globl\tg_gtmain_mc_prompt_active_flag\n"
    "\t.globl\tg_gtmain_mc_slot_change_active\ng_gtmain_mc_slot_change_active = g_gtmain_mc_prompt_active_flag\n"
    "\t.globl\tg_gtmain_tune_submenu_state\n"
    "\t.globl\tg_gtmain_us_tune_sub_active\ng_gtmain_us_tune_sub_active = g_gtmain_tune_submenu_state\n"
    "\t.globl\tg_gtmain_tune_part_preview_style\n"
    "\t.globl\tg_gtmain_tune_help_text_ptr\n"
    "\t.globl\tg_gtmain_tune_part_desc_ptrs\n"
    "\t.globl\tg_gtmain_tune_part_rows\n"
    "\t.globl\tg_gtmain_us_tune_category_idx\n"
    "\t.globl\tg_gtmain_tune_part_category_id\ng_gtmain_tune_part_category_id = g_gtmain_us_tune_category_idx\n"
    "\t.globl\tg_gtmain_tune_setup_tab_index\n"
    "\t.globl\tg_gtmain_tune_mc_reload_pending\n"
    "\t.globl\tg_gtos_setting_new_slot_idx_us\n"
    "\t.globl\tg_gtmain_setting_new_slot_index\ng_gtmain_setting_new_slot_index = g_gtos_setting_new_slot_idx_us\n"
    "\t.globl\tg_gtos_setting_records_ptr\n"
    "\t.globl\tg_gtmain_setting_file_entries_ptr\ng_gtmain_setting_file_entries_ptr = g_gtos_setting_records_ptr\n"
    "\t.globl\tg_gtos_setting_list_entries_us\n"
    "\t.globl\tg_gtmain_setting_list_items_ptr\ng_gtmain_setting_list_items_ptr = g_gtos_setting_list_entries_us\n"
    "\t.globl\tg_gtos_setting_compat_flags_us\n"
    "\t.globl\tg_gtmain_setting_list_flags_ptr\ng_gtmain_setting_list_flags_ptr = g_gtos_setting_compat_flags_us\n"
    "\t.globl\tg_gtos_setting_list_ops_us\n"
    "\t.globl\tg_gtmain_setting_has_free_slot\ng_gtmain_setting_has_free_slot = g_gtos_setting_list_ops_us\n"
    "\t.globl\tg_gtos_setting_delete_mode\n"
    "\t.globl\tg_gtmain_setting_list_flag_a\ng_gtmain_setting_list_flag_a = g_gtos_setting_delete_mode\n"
    "\t.globl\tg_gtos_setting_delete_mode_us\ng_gtos_setting_delete_mode_us = g_gtos_setting_delete_mode\n"
    "\t.globl\tg_gtos_setting_delete_anim\n"
    "\t.globl\tg_gtmain_setting_list_flag_b\ng_gtmain_setting_list_flag_b = g_gtos_setting_delete_anim\n"
    "\t.globl\tg_gtmain_setting_name_input_buf\n"
    "\t.globl\tg_gtmain_replay_list_items_ptr\n"
    "\t.globl\tg_gtmain_replay_need_sectors\n"
    "\t.globl\tg_gtmain_replay_folder_blocks\n"
    "\t.globl\tg_gtos_replay_selected_blocks_eu\ng_gtos_replay_selected_blocks_eu = g_gtmain_replay_folder_blocks\n"
    "\t.globl\tg_gtmain_eu_mc_replay_max_blocks\n"
    "\t.globl\tg_gtmain_replay_folder_max_blocks\ng_gtmain_replay_folder_max_blocks = g_gtmain_eu_mc_replay_max_blocks\n"
    "\t.globl\tg_gtmain_replay_title_edited_flag\n"
    "\t.globl\tg_gtmain_replay_list_delete_active\n"
    "\t.globl\tg_gtmain_replay_list_delete_pulse\n"
    "\t.globl\tg_gtmain_replay_list_normal_select\n"
    "\t.globl\tg_gtmain_replay_list_dim_slots\n"
    "\t.globl\tg_gtmain_replay_list_delete_timer\n"
    "\t.globl\tg_gtmain_replay_list_selected_idx\n"
    "\t.globl\tg_gtmain_tuning_transition_timer\n"
    "\t.globl\tg_gtmain_gap_sector_times\n"
    "\t.globl\tg_gtmain_gap_sector_lap_prio\n"
    "\t.globl\tg_gtmain_gap_sector_write_cnt\n"
    "\t.globl\tg_gtmain_gap_sector_read_idx\n"
    "\t.globl\tg_gtmain_gap_sector_car_ids\n"
    "\t.globl\tg_cd_ring_ptrs\n"
    "\t.globl\tg_cd_ring_cur_dst\n"
    "\t.globl\tg_cd_ring_write_idx\n"
    "\t.globl\tg_cd_ring_queued_cnt\n"
    "\t.globl\tg_cd_ring_rem_sectors\n"
    "\t.globl\tg_gtmain_carinf_filename_buf\n"
    "\t.globl\tg_gtmain_mc_open_fd\n"
    "\t.globl\tg_gtmain_sprintf_cursor\n"
    "\t.globl\tg_sound_voice_state\n"
    "\t.globl\tg_sound_reverb_active\n"
    "\t.globl\tg_sound_reverb_dirty\n"
    "\t.globl\tg_sound_voices\n"
    "\t.globl\tg_seq_state\n"
    "\t.globl\tg_seq_tick_rate\n"
);
#elif GT_LOCALE_EU
static unsigned char s_gtmain_bss_eu_origin[0x14];
static unsigned char g_gtmain_main_vsync_node[0x4];
static unsigned char s_seg_0_1[0x4];
static unsigned char g_gtmain_camera_event_frac_q12[0x4];
static unsigned char g_gtmain_is_single_race_flag[0x4];
static unsigned char g_gtmain_carinf_lookup_buf[0x4];
static unsigned char s_seg_3_1[0x4];
static unsigned char g_gtmain_lic_desc_ptrs[0x4];
static unsigned char s_seg_4_1[0x6c];
static unsigned char g_gtmain_scenario_setup_ptr[0x4];
static unsigned char g_gtmain_pause_menu_box[0x8];
static unsigned char g_gtmain_recorded_lap_count[0x8];
static unsigned char g_gtmain_lap_time_text_buf[0x10];
static unsigned char gap_text[0x10];
static unsigned char g_gtmain_flare_alloc_bitmap[0x10];
static unsigned char g_gtmain_flare_pool[0x1000];
static unsigned char g_gtmain_tex_slot_array_ptr[0x4];
static unsigned char g_gtmain_tex_slot_count[0x4];
static unsigned char g_gtmain_car_engine_inst_ptrs[0x4];
static unsigned char g_gtmain_car_engine_inst_ptr_1[0x4];
static unsigned char s_seg_15_1[0x8];
static unsigned char g_gtmain_common_inst_bank_hdr[0x1c];
static unsigned char g_gtmain_sfx_entry_table[0x4];
static unsigned char s_seg_17_1[0x4e0];
static unsigned char g_gtmain_car_engine_inst_buf[0x400];
static unsigned char g_gtmain_car_engine_loaded_ids[0x8];
static unsigned char g_gtmain_next_menu_screen_ptr[0x4];
static unsigned char g_gtmain_menu_transition_timer;
static unsigned char g_gtmain_menu_transition_phase;
static unsigned char g_gtmain_eu_xa_poll_state[0x2];
static unsigned char machine_get_state[0x4];
static unsigned char g_gtmain_mc_prompt_active_flag[0x4];
static unsigned char g_gtmain_eu_tune_sub_active;
static unsigned char g_gtmain_tune_part_preview_style;
static unsigned char s_seg_27_1[0x2];
static unsigned char g_gtmain_tune_help_text_ptr[0x4];
static unsigned char g_gtmain_tune_part_desc_ptrs[0x8];
static unsigned char g_gtmain_tune_part_rows[0x60];
static unsigned char g_gtmain_eu_tune_category_idx;
static unsigned char g_gtmain_tune_setup_tab_index;
static unsigned char g_gtmain_tune_mc_reload_pending[0x2];
static unsigned char s_seg_33_1[0x4];
static unsigned char g_gtos_setting_new_slot_idx_eu[0x4];
static unsigned char g_gtos_setting_records_ptr[0x4];
static unsigned char g_gtos_setting_list_entries_eu[0x4];
static unsigned char g_gtos_setting_compat_flags_eu[0x4];
static unsigned char g_gtos_setting_list_ops_eu;
static unsigned char g_gtos_setting_delete_mode;
static unsigned char g_gtos_setting_delete_anim[0x2];
static unsigned char s_seg_40_1[0x4];
static unsigned char g_gtmain_setting_name_input_buf[0x18];
static unsigned char g_gtmain_replay_list_items_ptr[0x4];
static unsigned char g_gtmain_replay_need_sectors[0x2];
static unsigned char g_gtmain_replay_folder_blocks;
static unsigned char g_gtmain_eu_mc_replay_max_blocks;
static unsigned char g_gtmain_replay_title_edited_flag;
static unsigned char g_gtmain_replay_list_delete_active;
static unsigned char g_gtmain_replay_list_delete_pulse;
static unsigned char g_gtmain_replay_list_normal_select;
static unsigned char g_gtmain_replay_list_dim_slots;
static unsigned char g_gtmain_replay_list_delete_timer;
static unsigned char g_gtmain_replay_list_selected_idx[0x2];
static unsigned char g_gtmain_tuning_transition_timer[0x4];
static unsigned char g_gtmain_gap_sector_times[0x4];
static unsigned char s_seg_54_1[0xbc];
static unsigned char g_gtmain_gap_sector_lap_prio[0x4];
static unsigned char s_seg_55_1[0x1c];
static unsigned char g_gtmain_gap_sector_write_cnt[0x4];
static unsigned char s_seg_56_1[0x1c];
static unsigned char g_gtmain_gap_sector_read_idx[0x4];
static unsigned char s_seg_57_1[0x1c];
static unsigned char g_gtmain_gap_sector_car_ids[0x4];
static unsigned char s_seg_58_1[0xbc];
static unsigned char g_cd_ring_ptrs[0x4];
static unsigned char g_cd_ring_cur_dst[0x4];
static unsigned char g_cd_ring_write_idx[0x4];
static unsigned char g_cd_ring_queued_cnt[0x4];
static unsigned char g_cd_ring_rem_sectors[0x4];
static unsigned char g_gtmain_carinf_filename_buf[0x10];
static unsigned char g_gtmain_mc_open_fd[0x4];
static unsigned char g_gtmain_sprintf_cursor[0x4];
static unsigned char g_sound_voice_state;
static unsigned char g_sound_reverb_active;
static unsigned char g_sound_reverb_dirty[0x2];
static unsigned char s_seg_69_1[0x4];
static unsigned char g_sound_voices[0x3c8];
static unsigned char g_seq_state[0x4];
static unsigned char g_seq_tick_rate[0x4];
static unsigned char s_seg_72_1[0x2d8];

asm(
    "\t.globl\tg_gtmain_main_vsync_node\n"
    "\t.globl\tg_gtmain_camera_event_frac_q12\n"
    "\t.globl\tg_gtmain_is_single_race_flag\n"
    "\t.globl\tg_gtmain_carinf_lookup_buf\n"
    "\t.globl\tg_gtmain_lic_desc_ptrs\n"
    "\t.globl\tg_gtmain_scenario_setup_ptr\n"
    "\t.globl\tg_gtmain_pause_menu_box\n"
    "\t.globl\tg_gtmain_eu_pause_menu_box\ng_gtmain_eu_pause_menu_box = g_gtmain_pause_menu_box\n"
    "\t.globl\tg_gtmain_recorded_lap_count\n"
    "\t.globl\tg_gtmain_lap_time_text_buf\n"
    "\t.globl\tgap_text\n"
    "\t.globl\tg_gtmain_flare_alloc_bitmap\n"
    "\t.globl\tg_gtmain_flare_pool\n"
    "\t.globl\tg_gtmain_tex_slot_array_ptr\n"
    "\t.globl\tg_gtmain_tex_slot_count\n"
    "\t.globl\tg_gtmain_car_engine_inst_ptrs\n"
    "\t.globl\tg_gtmain_car_engine_inst_ptr_1\n"
    "\t.globl\tg_gtmain_common_inst_bank_hdr\n"
    "\t.globl\tg_gtmain_sfx_entry_table\n"
    "\t.globl\tg_gtmain_car_engine_inst_buf\n"
    "\t.globl\tg_gtmain_car_engine_loaded_ids\n"
    "\t.globl\tg_gtmain_next_menu_screen_ptr\n"
    "\t.globl\tg_gtmain_menu_transition_timer\n"
    "\t.globl\tg_gtmain_menu_transition_phase\n"
    "\t.globl\tg_gtmain_eu_xa_poll_state\n"
    "\t.globl\tg_gtmain_menu_xa_bgm_active\ng_gtmain_menu_xa_bgm_active = g_gtmain_eu_xa_poll_state\n"
    "\t.globl\tmachine_get_state\n"
    "\t.globl\tg_gtmain_mc_prompt_active_flag\n"
    "\t.globl\tg_gtmain_mc_slot_change_active\ng_gtmain_mc_slot_change_active = g_gtmain_mc_prompt_active_flag\n"
    "\t.globl\tg_gtmain_eu_tune_sub_active\n"
    "\t.globl\tg_gtmain_tune_submenu_state\ng_gtmain_tune_submenu_state = g_gtmain_eu_tune_sub_active\n"
    "\t.globl\tg_gtmain_tune_part_preview_style\n"
    "\t.globl\tg_gtmain_tune_help_text_ptr\n"
    "\t.globl\tg_gtmain_tune_part_desc_ptrs\n"
    "\t.globl\tg_gtmain_tune_part_rows\n"
    "\t.globl\tg_gtmain_eu_tune_category_idx\n"
    "\t.globl\tg_gtmain_tune_part_category_id\ng_gtmain_tune_part_category_id = g_gtmain_eu_tune_category_idx\n"
    "\t.globl\tg_gtmain_tune_setup_tab_index\n"
    "\t.globl\tg_gtmain_tune_mc_reload_pending\n"
    "\t.globl\tg_gtos_setting_new_slot_idx_eu\n"
    "\t.globl\tg_gtmain_setting_new_slot_index\ng_gtmain_setting_new_slot_index = g_gtos_setting_new_slot_idx_eu\n"
    "\t.globl\tg_gtos_setting_records_ptr\n"
    "\t.globl\tg_gtmain_setting_file_entries_ptr\ng_gtmain_setting_file_entries_ptr = g_gtos_setting_records_ptr\n"
    "\t.globl\tg_gtos_setting_list_entries_eu\n"
    "\t.globl\tg_gtmain_setting_list_items_ptr\ng_gtmain_setting_list_items_ptr = g_gtos_setting_list_entries_eu\n"
    "\t.globl\tg_gtos_setting_compat_flags_eu\n"
    "\t.globl\tg_gtmain_setting_list_flags_ptr\ng_gtmain_setting_list_flags_ptr = g_gtos_setting_compat_flags_eu\n"
    "\t.globl\tg_gtos_setting_list_ops_eu\n"
    "\t.globl\tg_gtmain_setting_has_free_slot\ng_gtmain_setting_has_free_slot = g_gtos_setting_list_ops_eu\n"
    "\t.globl\tg_gtos_setting_delete_mode\n"
    "\t.globl\tg_gtmain_setting_list_flag_a\ng_gtmain_setting_list_flag_a = g_gtos_setting_delete_mode\n"
    "\t.globl\tg_gtos_setting_delete_mode_eu\ng_gtos_setting_delete_mode_eu = g_gtos_setting_delete_mode\n"
    "\t.globl\tg_gtos_setting_delete_anim\n"
    "\t.globl\tg_gtmain_setting_list_flag_b\ng_gtmain_setting_list_flag_b = g_gtos_setting_delete_anim\n"
    "\t.globl\tg_gtmain_setting_name_input_buf\n"
    "\t.globl\tg_gtmain_replay_list_items_ptr\n"
    "\t.globl\tg_gtmain_replay_need_sectors\n"
    "\t.globl\tg_gtmain_replay_folder_blocks\n"
    "\t.globl\tg_gtos_replay_selected_blocks_eu\ng_gtos_replay_selected_blocks_eu = g_gtmain_replay_folder_blocks\n"
    "\t.globl\tg_gtmain_eu_mc_replay_max_blocks\n"
    "\t.globl\tg_gtmain_replay_folder_max_blocks\ng_gtmain_replay_folder_max_blocks = g_gtmain_eu_mc_replay_max_blocks\n"
    "\t.globl\tg_gtmain_replay_title_edited_flag\n"
    "\t.globl\tg_gtmain_replay_list_delete_active\n"
    "\t.globl\tg_gtmain_replay_list_delete_pulse\n"
    "\t.globl\tg_gtmain_replay_list_normal_select\n"
    "\t.globl\tg_gtmain_replay_list_dim_slots\n"
    "\t.globl\tg_gtmain_replay_list_delete_timer\n"
    "\t.globl\tg_gtmain_replay_list_selected_idx\n"
    "\t.globl\tg_gtmain_tuning_transition_timer\n"
    "\t.globl\tg_gtmain_gap_sector_times\n"
    "\t.globl\tg_gtmain_gap_sector_lap_prio\n"
    "\t.globl\tg_gtmain_gap_sector_write_cnt\n"
    "\t.globl\tg_gtmain_gap_sector_read_idx\n"
    "\t.globl\tg_gtmain_gap_sector_car_ids\n"
    "\t.globl\tg_cd_ring_ptrs\n"
    "\t.globl\tg_cd_ring_cur_dst\n"
    "\t.globl\tg_cd_ring_write_idx\n"
    "\t.globl\tg_cd_ring_queued_cnt\n"
    "\t.globl\tg_cd_ring_rem_sectors\n"
    "\t.globl\tg_gtmain_carinf_filename_buf\n"
    "\t.globl\tg_gtmain_mc_open_fd\n"
    "\t.globl\tg_gtmain_sprintf_cursor\n"
    "\t.globl\tg_sound_voice_state\n"
    "\t.globl\tg_sound_reverb_active\n"
    "\t.globl\tg_sound_reverb_dirty\n"
    "\t.globl\tg_sound_voices\n"
    "\t.globl\tg_seq_state\n"
    "\t.globl\tg_seq_tick_rate\n"
);
#else
static unsigned char s_gtmain_bss_jp_origin[0x8];
static unsigned char g_gtmain_main_vsync_node[0x8];
static unsigned char g_gtmain_camera_event_frac_q12[0x4];
static unsigned char g_gtmain_is_single_race_flag[0x4];
static unsigned char g_gtmain_carinf_lookup_buf[0x8];
static unsigned char g_gtmain_scenario_setup_ptr[0x4];
static unsigned char g_gtmain_pause_menu_box[0x4];
static unsigned char s_seg_5_1[0x4];
static unsigned char g_gtmain_recorded_lap_count[0x4];
static unsigned char s_seg_6_1[0x4];
static unsigned char g_gtmain_lap_time_text_buf[0x4];
static unsigned char s_seg_7_1[0xc];
static unsigned char gap_text[0x4];
static unsigned char s_seg_8_1[0xc];
static unsigned char g_gtmain_flare_alloc_bitmap[0x4];
static unsigned char s_seg_9_1[0xc];
static unsigned char g_gtmain_flare_pool[0x4];
static unsigned char s_seg_10_1[0xffc];
static unsigned char g_gtmain_tex_slot_array_ptr[0x4];
static unsigned char g_gtmain_tex_slot_count[0x4];
static unsigned char g_gtmain_car_engine_inst_ptrs[0x4];
static unsigned char g_gtmain_car_engine_inst_ptr_1[0xc];
static unsigned char g_gtmain_common_inst_bank_hdr[0x4];
static unsigned char s_seg_15_1[0x18];
static unsigned char g_gtmain_sfx_entry_table[0x4e4];
static unsigned char g_gtmain_car_engine_inst_buf[0x4];
static unsigned char s_seg_17_1[0x3fc];
static unsigned char g_gtmain_car_engine_loaded_ids[0x4];
static unsigned char s_seg_18_1[0x4];
static unsigned char g_gtmain_next_menu_screen_ptr[0x4];
static unsigned char g_gtmain_menu_transition_timer;
static unsigned char g_gtmain_menu_transition_phase;
static unsigned char g_gtmain_menu_xa_bgm_active[0x2];
static unsigned char machine_get_state[0x4];
static unsigned char g_gtmain_mc_prompt_active_flag[0x4];
static unsigned char g_gtmain_tune_submenu_state;
static unsigned char g_gtmain_tune_part_preview_style;
static unsigned char s_seg_26_1[0x2];
static unsigned char g_gtmain_tune_help_text_ptr[0x4];
static unsigned char g_gtmain_tune_part_desc_ptrs[0x4];
static unsigned char s_seg_28_1[0x4];
static unsigned char g_gtmain_tune_part_rows[0x4];
static unsigned char s_seg_29_1[0x5c];
static unsigned char g_gtmain_tune_part_category_id;
static unsigned char g_gtmain_tune_setup_tab_index;
static unsigned char g_gtmain_tune_mc_reload_pending[0x2];
static unsigned char s_seg_32_1[0x4];
static unsigned char g_gtos_setting_new_slot_idx[0x4];
static unsigned char g_gtos_setting_records_ptr[0x4];
static unsigned char g_gtos_setting_menu_entries[0x4];
static unsigned char g_gtos_setting_entry_flags[0x4];
static unsigned char g_gtos_setting_ui_flags;
static unsigned char g_gtos_setting_delete_mode;
static unsigned char g_gtos_setting_delete_anim[0x2];
static unsigned char s_seg_39_1[0x4];
static unsigned char g_gtmain_setting_name_input_buf[0x4];
static unsigned char s_seg_40_1[0x14];
static unsigned char g_gtmain_replay_list_items_ptr[0x4];
static unsigned char g_gtmain_replay_need_sectors[0x2];
static unsigned char g_gtmain_replay_folder_blocks;
static unsigned char g_gtmain_replay_folder_max_blocks;
static unsigned char g_gtmain_replay_title_edited_flag;
static unsigned char g_gtmain_replay_list_delete_active;
static unsigned char g_gtmain_replay_list_delete_pulse;
static unsigned char g_gtmain_replay_list_normal_select;
static unsigned char g_gtmain_replay_list_dim_slots;
static unsigned char g_gtmain_replay_list_delete_timer;
static unsigned char g_gtmain_replay_list_selected_idx[0x2];
static unsigned char g_gtmain_tuning_transition_timer[0x4];
static unsigned char g_gtmain_gap_sector_times[0xc0];
static unsigned char g_gtmain_gap_sector_lap_prio[0x20];
static unsigned char g_gtmain_gap_sector_write_cnt[0x20];
static unsigned char g_gtmain_gap_sector_read_idx[0x20];
static unsigned char g_gtmain_gap_sector_car_ids[0xc0];
static unsigned char g_cd_ring_ptrs[0x4];
static unsigned char g_cd_ring_cur_dst[0x4];
static unsigned char g_cd_ring_write_idx[0x4];
static unsigned char g_cd_ring_queued_cnt[0x4];
static unsigned char g_cd_ring_rem_sectors[0x4];
static unsigned char g_gtmain_carinf_filename_buf[0x4];
static unsigned char s_seg_63_1[0xc];
static unsigned char g_gtmain_mc_open_fd[0x4];
static unsigned char g_gtmain_sprintf_cursor[0x4];
static unsigned char g_sound_voice_state;
static unsigned char g_sound_reverb_active;
static unsigned char g_sound_reverb_dirty[0x2];
static unsigned char s_seg_68_1[0x4];
static unsigned char g_sound_voices[0x4];
static unsigned char s_seg_69_1[0x3c4];
static unsigned char g_seq_state[0x4];
static unsigned char g_seq_tick_rate[0x2d8];

asm(
    "\t.globl\tg_gtmain_main_vsync_node\n"
    "\t.globl\tg_gtmain_camera_event_frac_q12\n"
    "\t.globl\tg_gtmain_is_single_race_flag\n"
    "\t.globl\tg_gtmain_carinf_lookup_buf\n"
    "\t.globl\tg_gtmain_scenario_setup_ptr\n"
    "\t.globl\tg_gtmain_pause_menu_box\n"
    "\t.globl\tg_gtmain_recorded_lap_count\n"
    "\t.globl\tg_gtmain_lap_time_text_buf\n"
    "\t.globl\tgap_text\n"
    "\t.globl\tg_gtmain_flare_alloc_bitmap\n"
    "\t.globl\tg_gtmain_flare_pool\n"
    "\t.globl\tg_gtmain_tex_slot_array_ptr\n"
    "\t.globl\tg_gtmain_tex_slot_count\n"
    "\t.globl\tg_gtmain_car_engine_inst_ptrs\n"
    "\t.globl\tg_gtmain_car_engine_inst_ptr_1\n"
    "\t.globl\tg_gtmain_common_inst_bank_hdr\n"
    "\t.globl\tg_gtmain_sfx_entry_table\n"
    "\t.globl\tg_gtmain_car_engine_inst_buf\n"
    "\t.globl\tg_gtmain_car_engine_loaded_ids\n"
    "\t.globl\tg_gtmain_next_menu_screen_ptr\n"
    "\t.globl\tg_gtmain_menu_transition_timer\n"
    "\t.globl\tg_gtmain_menu_transition_phase\n"
    "\t.globl\tg_gtmain_menu_xa_bgm_active\n"
    "\t.globl\tmachine_get_state\n"
    "\t.globl\tg_gtmain_mc_prompt_active_flag\n"
    "\t.globl\tg_gtmain_mc_slot_change_active\ng_gtmain_mc_slot_change_active = g_gtmain_mc_prompt_active_flag\n"
    "\t.globl\tg_gtmain_tune_submenu_state\n"
    "\t.globl\tg_gtmain_tune_part_preview_style\n"
    "\t.globl\tg_gtmain_tune_help_text_ptr\n"
    "\t.globl\tg_gtmain_tune_part_desc_ptrs\n"
    "\t.globl\tg_gtmain_tune_part_rows\n"
    "\t.globl\tg_gtmain_tune_part_category_id\n"
    "\t.globl\tg_gtmain_tune_setup_tab_index\n"
    "\t.globl\tg_gtmain_tune_mc_reload_pending\n"
    "\t.globl\tg_gtos_setting_new_slot_idx\n"
    "\t.globl\tg_gtmain_setting_new_slot_index\ng_gtmain_setting_new_slot_index = g_gtos_setting_new_slot_idx\n"
    "\t.globl\tg_gtos_setting_records_ptr\n"
    "\t.globl\tg_gtmain_setting_file_entries_ptr\ng_gtmain_setting_file_entries_ptr = g_gtos_setting_records_ptr\n"
    "\t.globl\tg_gtos_setting_menu_entries\n"
    "\t.globl\tg_gtmain_setting_list_items_ptr\ng_gtmain_setting_list_items_ptr = g_gtos_setting_menu_entries\n"
    "\t.globl\tg_gtos_setting_entry_flags\n"
    "\t.globl\tg_gtmain_setting_list_flags_ptr\ng_gtmain_setting_list_flags_ptr = g_gtos_setting_entry_flags\n"
    "\t.globl\tg_gtos_setting_ui_flags\n"
    "\t.globl\tg_gtmain_setting_has_free_slot\ng_gtmain_setting_has_free_slot = g_gtos_setting_ui_flags\n"
    "\t.globl\tg_gtos_setting_delete_mode\n"
    "\t.globl\tg_gtmain_setting_list_flag_a\ng_gtmain_setting_list_flag_a = g_gtos_setting_delete_mode\n"
    "\t.globl\tg_gtos_setting_delete_anim\n"
    "\t.globl\tg_gtmain_setting_list_flag_b\ng_gtmain_setting_list_flag_b = g_gtos_setting_delete_anim\n"
    "\t.globl\tg_gtmain_setting_name_input_buf\n"
    "\t.globl\tg_gtmain_replay_list_items_ptr\n"
    "\t.globl\tg_gtmain_replay_need_sectors\n"
    "\t.globl\tg_gtmain_replay_folder_blocks\n"
    "\t.globl\tg_gtmain_replay_folder_max_blocks\n"
    "\t.globl\tg_gtmain_replay_title_edited_flag\n"
    "\t.globl\tg_gtmain_replay_list_delete_active\n"
    "\t.globl\tg_gtmain_replay_list_delete_pulse\n"
    "\t.globl\tg_gtmain_replay_list_normal_select\n"
    "\t.globl\tg_gtmain_replay_list_dim_slots\n"
    "\t.globl\tg_gtmain_replay_list_delete_timer\n"
    "\t.globl\tg_gtmain_replay_list_selected_idx\n"
    "\t.globl\tg_gtmain_tuning_transition_timer\n"
    "\t.globl\tg_gtmain_gap_sector_times\n"
    "\t.globl\tg_gtmain_gap_sector_lap_prio\n"
    "\t.globl\tg_gtmain_gap_sector_write_cnt\n"
    "\t.globl\tg_gtmain_gap_sector_read_idx\n"
    "\t.globl\tg_gtmain_gap_sector_car_ids\n"
    "\t.globl\tg_cd_ring_ptrs\n"
    "\t.globl\tg_cd_ring_cur_dst\n"
    "\t.globl\tg_cd_ring_write_idx\n"
    "\t.globl\tg_cd_ring_queued_cnt\n"
    "\t.globl\tg_cd_ring_rem_sectors\n"
    "\t.globl\tg_gtmain_carinf_filename_buf\n"
    "\t.globl\tg_gtmain_mc_open_fd\n"
    "\t.globl\tg_gtmain_sprintf_cursor\n"
    "\t.globl\tg_sound_voice_state\n"
    "\t.globl\tg_sound_reverb_active\n"
    "\t.globl\tg_sound_reverb_dirty\n"
    "\t.globl\tg_sound_voices\n"
    "\t.globl\tg_seq_state\n"
    "\t.globl\tg_seq_tick_rate\n"
);
#endif
