/* GTMAIN low .bss globals. */
#include "bss_layout.h"
#include "inst_bank.h"
#include "spu_voice.h"
#include "sequencer.h"

union GtmainInstBankStorage {
    struct InstBank header;
    unsigned char raw[0x800];
};

BSS_ASSERT(sizeof(union GtmainInstBankStorage) == 0x800);
BSS_ASSERT(BSS_OFFSETOF(struct InstBank, samples) == 28);
BSS_ASSERT(sizeof(struct SpuVoiceState) == 968);
BSS_ASSERT(sizeof(struct GtosSequencer) == 724);

#if defined(VERSION_US) || defined(VERSION_EU)
struct GtmainLowBssWest {
    unsigned char bss_padding_1[0x14];
    char g_gtmain_main_vsync_node[0x8];
    int g_gtmain_camera_event_frac_q12;
    int g_gtmain_is_single_race_flag;
    char g_gtmain_carinf_lookup_buf[0x8];
    char g_gtmain_lic_desc_ptrs[0x70];
    int g_gtmain_scenario_setup_ptr;
    unsigned char g_gtmain_pause_menu_box[0x8];
    signed char g_gtmain_recorded_lap_count;
    unsigned char bss_padding_2[0x7];
    char g_gtmain_lap_time_text_buf[0x10];
    char gap_text[0x10];
    char g_gtmain_flare_alloc_bitmap[0x10];
    char g_gtmain_flare_pool[0x1000];
    int g_gtmain_tex_slot_array_ptr;
    int g_gtmain_tex_slot_count;
    /* Four live car engine bank pointers (g_gtmain_car_engine_inst_ptr_1 aliases slot [1]). */
    void *g_gtmain_car_engine_inst_ptrs[4];
    union GtmainInstBankStorage common_inst_bank;
    unsigned char bss_padding_4[0x100];
    unsigned char g_gtmain_car_engine_loaded_ids[0x8];
    int g_gtmain_next_menu_screen_ptr;
    char g_gtmain_menu_transition_timer[0x1];
    unsigned char g_gtmain_menu_transition_phase[0x1];
    char g_gtmain_menu_xa_bgm_active[0x2];
    void *machine_get_state;
    int g_gtmain_mc_slot_change_active;
    unsigned char g_gtmain_tune_submenu_state[0x1];
    char g_gtmain_tune_part_preview_style[0x3];
    int g_gtmain_tune_help_text_ptr;
    void *g_gtmain_tune_part_desc_ptrs;
    unsigned char bss_padding_5[0x4];
    unsigned char g_gtmain_tune_part_rows[0x60];
    unsigned char g_gtmain_tune_part_category_id;
    unsigned char g_gtmain_tune_setup_tab_index[0x1];
    unsigned char g_gtmain_tune_mc_reload_pending[0x6];
    unsigned short g_gtos_setting_new_slot_idx_us;
    unsigned char bss_padding_6[0x2];
    void *g_gtos_setting_records_ptr;
    int g_gtos_setting_list_entries_us;
    int g_gtos_setting_compat_flags_us;
    unsigned char g_gtos_setting_list_ops_us;
    char g_gtos_setting_delete_mode_us;
    signed char g_gtos_setting_delete_anim;
    unsigned char bss_padding_7[0x5];
    char g_gtmain_setting_name_input_buf[0x18];
    int g_gtmain_replay_list_items_ptr;
    short g_gtmain_replay_need_sectors;
    signed char g_gtos_replay_selected_blocks_eu;
    signed char g_gtmain_eu_mc_replay_max_blocks;
    signed char g_gtmain_replay_title_edited_flag;
    signed char g_gtmain_replay_list_delete_active;
    unsigned char g_gtmain_replay_list_delete_pulse[0x1];
    unsigned char g_gtmain_replay_list_normal_select[0x1];
    unsigned char g_gtmain_replay_list_dim_slots[0x1];
    char g_gtmain_replay_list_delete_timer[0x1];
    short g_gtmain_replay_list_selected_idx;
    unsigned char g_gtmain_tuning_transition_timer[0x4];
    unsigned char g_gtmain_gap_sector_times[0xc0];
    unsigned char g_gtmain_gap_sector_lap_prio[0x20];
    unsigned char g_gtmain_gap_sector_write_cnt[0x20];
    unsigned char g_gtmain_gap_sector_read_idx[0x20];
    unsigned char g_gtmain_gap_sector_car_ids[0xc0];
    void *g_gtmain_cd_stream_ring_ptrs;
    int g_gtmain_cd_stream_cur_dst;
    int g_gtmain_cd_stream_ring_idx;
    int g_gtmain_cd_stream_buffered_cnt;
    int g_gtmain_cd_stream_rem_sectors;
    char g_gtmain_carinf_filename_buf[0x10];
    int g_gtmain_mc_open_fd;
    int g_gtmain_sprintf_cursor;
    unsigned char g_gtmain_spu_driver_state[0x1];
    unsigned char g_gtmain_spu_reverb_active;
    unsigned char g_gtmain_spu_reverb_dirty;
    unsigned char bss_padding_8[0x5];
    struct { struct SpuVoiceState state; unsigned char tail_gap[8]; } spu_voice_pool;
    unsigned char bss_padding_9[0x2d8];
};
BSS_ASSERT(sizeof(struct GtmainLowBssWest) == 0x2388);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainLowBssWest, g_gtmain_flare_pool) == 0xe0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainLowBssWest, g_gtmain_car_engine_inst_ptrs) == 0x10e8);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainLowBssWest, g_gtmain_car_engine_inst_ptrs[1]) == 0x10ec);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainLowBssWest, common_inst_bank) == 0x10f8);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainLowBssWest, spu_voice_pool) == 0x1ce0);
static struct GtmainLowBssWest s_gtmain_low_bss;
#else
struct GtmainLowBssJp {
    unsigned char bss_padding_1[0x8];
    char g_gtmain_main_vsync_node[0x8];
    int g_gtmain_camera_event_frac_q12;
    int g_gtmain_is_single_race_flag;
    char g_gtmain_carinf_lookup_buf[0x8];
    int g_gtmain_scenario_setup_ptr;
    unsigned char g_gtmain_pause_menu_box[0x8];
    signed char g_gtmain_recorded_lap_count;
    unsigned char bss_padding_2[0x7];
    char g_gtmain_lap_time_text_buf[0x10];
    char gap_text[0x10];
    char g_gtmain_flare_alloc_bitmap[0x10];
    char g_gtmain_flare_pool[0x1000];
    int g_gtmain_tex_slot_array_ptr;
    int g_gtmain_tex_slot_count;
    /* Four live car engine bank pointers (g_gtmain_car_engine_inst_ptr_1 aliases slot [1]). */
    void *g_gtmain_car_engine_inst_ptrs[4];
    union GtmainInstBankStorage common_inst_bank;
    unsigned char bss_padding_4[0x100];
    unsigned char g_gtmain_car_engine_loaded_ids[0x8];
    int g_gtmain_next_menu_screen_ptr;
    char g_gtmain_menu_transition_timer[0x1];
    unsigned char g_gtmain_menu_transition_phase[0x1];
    char g_gtmain_menu_xa_bgm_active[0x2];
    void *machine_get_state;
    int g_gtmain_mc_slot_change_active;
    unsigned char g_gtmain_tune_submenu_state[0x1];
    char g_gtmain_tune_part_preview_style[0x3];
    int g_gtmain_tune_help_text_ptr;
    void *g_gtmain_tune_part_desc_ptrs;
    unsigned char bss_padding_5[0x4];
    unsigned char g_gtmain_tune_part_rows[0x60];
    unsigned char g_gtmain_tune_part_category_id;
    unsigned char g_gtmain_tune_setup_tab_index[0x1];
    unsigned char g_gtmain_tune_mc_reload_pending[0x6];
    unsigned short g_gtos_setting_new_slot_idx;
    unsigned char bss_padding_6[0x2];
    void *g_gtos_setting_records_ptr;
    int g_gtos_setting_menu_entries;
    int g_gtos_setting_entry_flags;
    unsigned char g_gtos_setting_ui_flags;
    char g_gtos_setting_delete_mode;
    signed char g_gtos_setting_delete_anim;
    unsigned char bss_padding_7[0x5];
    char g_gtmain_setting_name_input_buf[0x18];
    int g_gtmain_replay_list_items_ptr;
    short g_gtmain_replay_need_sectors;
    signed char g_gtmain_replay_folder_blocks;
    signed char g_gtmain_replay_folder_max_blocks;
    signed char g_gtmain_replay_title_edited_flag;
    signed char g_gtmain_replay_list_delete_active;
    unsigned char g_gtmain_replay_list_delete_pulse[0x1];
    unsigned char g_gtmain_replay_list_normal_select[0x1];
    unsigned char g_gtmain_replay_list_dim_slots[0x1];
    char g_gtmain_replay_list_delete_timer[0x1];
    short g_gtmain_replay_list_selected_idx;
    unsigned char g_gtmain_tuning_transition_timer[0x4];
    unsigned char g_gtmain_gap_sector_times[0xc0];
    unsigned char g_gtmain_gap_sector_lap_prio[0x20];
    unsigned char g_gtmain_gap_sector_write_cnt[0x20];
    unsigned char g_gtmain_gap_sector_read_idx[0x20];
    unsigned char g_gtmain_gap_sector_car_ids[0xc0];
    void *g_gtmain_cd_stream_ring_ptrs;
    int g_gtmain_cd_stream_cur_dst;
    int g_gtmain_cd_stream_ring_idx;
    int g_gtmain_cd_stream_buffered_cnt;
    int g_gtmain_cd_stream_rem_sectors;
    char g_gtmain_carinf_filename_buf[0x10];
    int g_gtmain_mc_open_fd;
    int g_gtmain_sprintf_cursor;
    unsigned char g_gtmain_spu_driver_state[0x1];
    unsigned char g_gtmain_spu_reverb_active;
    unsigned char g_gtmain_spu_reverb_dirty;
    unsigned char bss_padding_8[0x5];
    struct { struct SpuVoiceState state; unsigned char tail_gap[8]; } spu_voice_pool;
    unsigned char bss_padding_9[0x2d8];
};
BSS_ASSERT(sizeof(struct GtmainLowBssJp) == 0x230c);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainLowBssJp, g_gtmain_flare_pool) == 0x64);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainLowBssJp, g_gtmain_car_engine_inst_ptrs) == 0x106c);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainLowBssJp, g_gtmain_car_engine_inst_ptrs[1]) == 0x1070);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainLowBssJp, common_inst_bank) == 0x107c);
BSS_ASSERT(BSS_OFFSETOF(struct GtmainLowBssJp, spu_voice_pool) == 0x1c64);
static struct GtmainLowBssJp s_gtmain_low_bss;
#endif

asm(
#ifdef VERSION_US
    "\t.globl\tg_gtmain_main_vsync_node\ng_gtmain_main_vsync_node = s_gtmain_low_bss + 0x14\n"
    "\t.globl\tg_gtmain_camera_event_frac_q12\ng_gtmain_camera_event_frac_q12 = s_gtmain_low_bss + 0x1c\n"
    "\t.globl\tg_gtmain_is_single_race_flag\ng_gtmain_is_single_race_flag = s_gtmain_low_bss + 0x20\n"
    "\t.globl\tg_gtmain_carinf_lookup_buf\ng_gtmain_carinf_lookup_buf = s_gtmain_low_bss + 0x24\n"
    "\t.globl\tg_gtmain_lic_desc_ptrs\ng_gtmain_lic_desc_ptrs = s_gtmain_low_bss + 0x2c\n"
    "\t.globl\tg_gtmain_scenario_setup_ptr\ng_gtmain_scenario_setup_ptr = s_gtmain_low_bss + 0x9c\n"
    "\t.globl\tg_gtmain_pause_menu_box\ng_gtmain_pause_menu_box = s_gtmain_low_bss + 0xa0\n"
    "\t.globl\tg_gtmain_recorded_lap_count\ng_gtmain_recorded_lap_count = s_gtmain_low_bss + 0xa8\n"
    "\t.globl\tg_gtmain_lap_time_text_buf\ng_gtmain_lap_time_text_buf = s_gtmain_low_bss + 0xb0\n"
    "\t.globl\tgap_text\ngap_text = s_gtmain_low_bss + 0xc0\n"
    "\t.globl\tg_gtmain_flare_alloc_bitmap\ng_gtmain_flare_alloc_bitmap = s_gtmain_low_bss + 0xd0\n"
    "\t.globl\tg_gtmain_flare_pool\ng_gtmain_flare_pool = s_gtmain_low_bss + 0xe0\n"
    "\t.globl\tg_gtmain_tex_slot_array_ptr\ng_gtmain_tex_slot_array_ptr = s_gtmain_low_bss + 0x10e0\n"
    "\t.globl\tg_gtmain_tex_slot_count\ng_gtmain_tex_slot_count = s_gtmain_low_bss + 0x10e4\n"
    "\t.globl\tg_gtmain_car_engine_inst_ptrs\ng_gtmain_car_engine_inst_ptrs = s_gtmain_low_bss + 0x10e8\n"
    "\t.globl\tg_gtmain_car_engine_inst_ptr_1\ng_gtmain_car_engine_inst_ptr_1 = s_gtmain_low_bss + 0x10ec\n"
    "\t.globl\tg_gtmain_common_inst_bank_hdr\ng_gtmain_common_inst_bank_hdr = s_gtmain_low_bss + 0x10f8\n"
    "\t.globl\tg_gtmain_sfx_entry_table\ng_gtmain_sfx_entry_table = s_gtmain_low_bss + 0x1114\n"
    "\t.globl\tg_gtmain_eu_sfx_entries_ptr\ng_gtmain_eu_sfx_entries_ptr = g_gtmain_sfx_entry_table\n"
    "\t.globl\tg_gtmain_car_engine_inst_buf\ng_gtmain_car_engine_inst_buf = s_gtmain_low_bss + 0x15f8\n"
    "\t.globl\tg_gtmain_car_engine_loaded_ids\ng_gtmain_car_engine_loaded_ids = s_gtmain_low_bss + 0x19f8\n"
    "\t.globl\tg_gtmain_next_menu_screen_ptr\ng_gtmain_next_menu_screen_ptr = s_gtmain_low_bss + 0x1a00\n"
    "\t.globl\tg_gtmain_menu_transition_timer\ng_gtmain_menu_transition_timer = s_gtmain_low_bss + 0x1a04\n"
    "\t.globl\tg_gtmain_menu_transition_phase\ng_gtmain_menu_transition_phase = s_gtmain_low_bss + 0x1a05\n"
    "\t.globl\tg_gtmain_menu_xa_bgm_active\ng_gtmain_menu_xa_bgm_active = s_gtmain_low_bss + 0x1a06\n"
    "\t.globl\tg_gtmain_us_xa_poll_state\ng_gtmain_us_xa_poll_state = g_gtmain_menu_xa_bgm_active\n"
    "\t.globl\tmachine_get_state\nmachine_get_state = s_gtmain_low_bss + 0x1a08\n"
    "\t.globl\tg_gtmain_mc_slot_change_active\ng_gtmain_mc_slot_change_active = s_gtmain_low_bss + 0x1a0c\n"
    "\t.globl\tg_gtmain_mc_prompt_active_flag\ng_gtmain_mc_prompt_active_flag = g_gtmain_mc_slot_change_active\n"
    "\t.globl\tg_gtmain_tune_submenu_state\ng_gtmain_tune_submenu_state = s_gtmain_low_bss + 0x1a10\n"
    "\t.globl\tg_gtmain_us_tune_sub_active\ng_gtmain_us_tune_sub_active = g_gtmain_tune_submenu_state\n"
    "\t.globl\tg_gtmain_tune_part_preview_style\ng_gtmain_tune_part_preview_style = s_gtmain_low_bss + 0x1a11\n"
    "\t.globl\tg_gtmain_tune_help_text_ptr\ng_gtmain_tune_help_text_ptr = s_gtmain_low_bss + 0x1a14\n"
    "\t.globl\tg_gtmain_tune_part_desc_ptrs\ng_gtmain_tune_part_desc_ptrs = s_gtmain_low_bss + 0x1a18\n"
    "\t.globl\tg_gtmain_tune_part_rows\ng_gtmain_tune_part_rows = s_gtmain_low_bss + 0x1a20\n"
    "\t.globl\tg_gtmain_tune_part_category_id\ng_gtmain_tune_part_category_id = s_gtmain_low_bss + 0x1a80\n"
    "\t.globl\tg_gtmain_us_tune_category_idx\ng_gtmain_us_tune_category_idx = g_gtmain_tune_part_category_id\n"
    "\t.globl\tg_gtmain_tune_setup_tab_index\ng_gtmain_tune_setup_tab_index = s_gtmain_low_bss + 0x1a81\n"
    "\t.globl\tg_gtmain_tune_mc_reload_pending\ng_gtmain_tune_mc_reload_pending = s_gtmain_low_bss + 0x1a82\n"
    "\t.globl\tg_gtos_setting_new_slot_idx_us\ng_gtos_setting_new_slot_idx_us = s_gtmain_low_bss + 0x1a88\n"
    "\t.globl\tg_gtmain_setting_new_slot_index\ng_gtmain_setting_new_slot_index = g_gtos_setting_new_slot_idx_us\n"
    "\t.globl\tg_gtos_setting_records_ptr\ng_gtos_setting_records_ptr = s_gtmain_low_bss + 0x1a8c\n"
    "\t.globl\tg_gtmain_setting_file_entries_ptr\ng_gtmain_setting_file_entries_ptr = g_gtos_setting_records_ptr\n"
    "\t.globl\tg_gtos_setting_list_entries_us\ng_gtos_setting_list_entries_us = s_gtmain_low_bss + 0x1a90\n"
    "\t.globl\tg_gtmain_setting_list_items_ptr\ng_gtmain_setting_list_items_ptr = g_gtos_setting_list_entries_us\n"
    "\t.globl\tg_gtos_setting_compat_flags_us\ng_gtos_setting_compat_flags_us = s_gtmain_low_bss + 0x1a94\n"
    "\t.globl\tg_gtmain_setting_list_flags_ptr\ng_gtmain_setting_list_flags_ptr = g_gtos_setting_compat_flags_us\n"
    "\t.globl\tg_gtos_setting_list_ops_us\ng_gtos_setting_list_ops_us = s_gtmain_low_bss + 0x1a98\n"
    "\t.globl\tg_gtmain_setting_has_free_slot\ng_gtmain_setting_has_free_slot = g_gtos_setting_list_ops_us\n"
    "\t.globl\tg_gtos_setting_delete_mode_us\ng_gtos_setting_delete_mode_us = s_gtmain_low_bss + 0x1a99\n"
    "\t.globl\tg_gtos_setting_delete_mode\ng_gtos_setting_delete_mode = g_gtos_setting_delete_mode_us\n"
    "\t.globl\tg_gtmain_setting_list_flag_a\ng_gtmain_setting_list_flag_a = g_gtos_setting_delete_mode_us\n"
    "\t.globl\tg_gtos_setting_delete_anim\ng_gtos_setting_delete_anim = s_gtmain_low_bss + 0x1a9a\n"
    "\t.globl\tg_gtmain_setting_list_flag_b\ng_gtmain_setting_list_flag_b = g_gtos_setting_delete_anim\n"
    "\t.globl\tg_gtmain_setting_name_input_buf\ng_gtmain_setting_name_input_buf = s_gtmain_low_bss + 0x1aa0\n"
    "\t.globl\tg_gtmain_replay_list_items_ptr\ng_gtmain_replay_list_items_ptr = s_gtmain_low_bss + 0x1ab8\n"
    "\t.globl\tg_gtmain_replay_need_sectors\ng_gtmain_replay_need_sectors = s_gtmain_low_bss + 0x1abc\n"
    "\t.globl\tg_gtos_replay_selected_blocks_eu\ng_gtos_replay_selected_blocks_eu = s_gtmain_low_bss + 0x1abe\n"
    "\t.globl\tg_gtmain_replay_folder_blocks\ng_gtmain_replay_folder_blocks = g_gtos_replay_selected_blocks_eu\n"
    "\t.globl\tg_gtmain_eu_mc_replay_max_blocks\ng_gtmain_eu_mc_replay_max_blocks = s_gtmain_low_bss + 0x1abf\n"
    "\t.globl\tg_gtmain_replay_folder_max_blocks\ng_gtmain_replay_folder_max_blocks = g_gtmain_eu_mc_replay_max_blocks\n"
    "\t.globl\tg_gtmain_replay_title_edited_flag\ng_gtmain_replay_title_edited_flag = s_gtmain_low_bss + 0x1ac0\n"
    "\t.globl\tg_gtmain_replay_list_delete_active\ng_gtmain_replay_list_delete_active = s_gtmain_low_bss + 0x1ac1\n"
    "\t.globl\tg_gtmain_replay_list_delete_pulse\ng_gtmain_replay_list_delete_pulse = s_gtmain_low_bss + 0x1ac2\n"
    "\t.globl\tg_gtmain_replay_list_normal_select\ng_gtmain_replay_list_normal_select = s_gtmain_low_bss + 0x1ac3\n"
    "\t.globl\tg_gtmain_replay_list_dim_slots\ng_gtmain_replay_list_dim_slots = s_gtmain_low_bss + 0x1ac4\n"
    "\t.globl\tg_gtmain_replay_list_delete_timer\ng_gtmain_replay_list_delete_timer = s_gtmain_low_bss + 0x1ac5\n"
    "\t.globl\tg_gtmain_replay_list_selected_idx\ng_gtmain_replay_list_selected_idx = s_gtmain_low_bss + 0x1ac6\n"
    "\t.globl\tg_gtmain_tuning_transition_timer\ng_gtmain_tuning_transition_timer = s_gtmain_low_bss + 0x1ac8\n"
    "\t.globl\tg_gtmain_gap_sector_times\ng_gtmain_gap_sector_times = s_gtmain_low_bss + 0x1acc\n"
    "\t.globl\tg_gtmain_gap_sector_lap_prio\ng_gtmain_gap_sector_lap_prio = s_gtmain_low_bss + 0x1b8c\n"
    "\t.globl\tg_gtmain_gap_sector_write_cnt\ng_gtmain_gap_sector_write_cnt = s_gtmain_low_bss + 0x1bac\n"
    "\t.globl\tg_gtmain_gap_sector_read_idx\ng_gtmain_gap_sector_read_idx = s_gtmain_low_bss + 0x1bcc\n"
    "\t.globl\tg_gtmain_gap_sector_car_ids\ng_gtmain_gap_sector_car_ids = s_gtmain_low_bss + 0x1bec\n"
    "\t.globl\tg_gtmain_cd_stream_ring_ptrs\ng_gtmain_cd_stream_ring_ptrs = s_gtmain_low_bss + 0x1cac\n"
    "\t.globl\tg_gtmain_cd_stream_cur_dst\ng_gtmain_cd_stream_cur_dst = s_gtmain_low_bss + 0x1cb0\n"
    "\t.globl\tg_gtmain_cd_stream_ring_idx\ng_gtmain_cd_stream_ring_idx = s_gtmain_low_bss + 0x1cb4\n"
    "\t.globl\tg_gtmain_cd_stream_buffered_cnt\ng_gtmain_cd_stream_buffered_cnt = s_gtmain_low_bss + 0x1cb8\n"
    "\t.globl\tg_gtmain_cd_stream_rem_sectors\ng_gtmain_cd_stream_rem_sectors = s_gtmain_low_bss + 0x1cbc\n"
    "\t.globl\tg_gtmain_carinf_filename_buf\ng_gtmain_carinf_filename_buf = s_gtmain_low_bss + 0x1cc0\n"
    "\t.globl\tg_gtmain_mc_open_fd\ng_gtmain_mc_open_fd = s_gtmain_low_bss + 0x1cd0\n"
    "\t.globl\tg_gtmain_sprintf_cursor\ng_gtmain_sprintf_cursor = s_gtmain_low_bss + 0x1cd4\n"
    "\t.globl\tg_gtmain_spu_driver_state\ng_gtmain_spu_driver_state = s_gtmain_low_bss + 0x1cd8\n"
    "\t.globl\tg_gtmain_spu_reverb_active\ng_gtmain_spu_reverb_active = s_gtmain_low_bss + 0x1cd9\n"
    "\t.globl\tg_gtmain_spu_reverb_dirty\ng_gtmain_spu_reverb_dirty = s_gtmain_low_bss + 0x1cda\n"
    "\t.globl\tg_gtmain_spu_voice_pool\ng_gtmain_spu_voice_pool = s_gtmain_low_bss + 0x1ce0\n"
    "\t.globl\tg_gtmain_seq_engine_state\ng_gtmain_seq_engine_state = s_gtmain_low_bss + 0x20a8\n"
    "\t.globl\tg_gtmain_seq_engine_tick_rate\ng_gtmain_seq_engine_tick_rate = s_gtmain_low_bss + 0x20ac\n"
#elif defined(VERSION_EU)
    "\t.globl\tg_gtmain_main_vsync_node\ng_gtmain_main_vsync_node = s_gtmain_low_bss + 0x14\n"
    "\t.globl\tg_gtmain_camera_event_frac_q12\ng_gtmain_camera_event_frac_q12 = s_gtmain_low_bss + 0x1c\n"
    "\t.globl\tg_gtmain_is_single_race_flag\ng_gtmain_is_single_race_flag = s_gtmain_low_bss + 0x20\n"
    "\t.globl\tg_gtmain_carinf_lookup_buf\ng_gtmain_carinf_lookup_buf = s_gtmain_low_bss + 0x24\n"
    "\t.globl\tg_gtmain_lic_desc_ptrs\ng_gtmain_lic_desc_ptrs = s_gtmain_low_bss + 0x2c\n"
    "\t.globl\tg_gtmain_scenario_setup_ptr\ng_gtmain_scenario_setup_ptr = s_gtmain_low_bss + 0x9c\n"
    "\t.globl\tg_gtmain_pause_menu_box\ng_gtmain_pause_menu_box = s_gtmain_low_bss + 0xa0\n"
    "\t.globl\tg_gtmain_eu_pause_menu_box\ng_gtmain_eu_pause_menu_box = g_gtmain_pause_menu_box\n"
    "\t.globl\tg_gtmain_recorded_lap_count\ng_gtmain_recorded_lap_count = s_gtmain_low_bss + 0xa8\n"
    "\t.globl\tg_gtmain_lap_time_text_buf\ng_gtmain_lap_time_text_buf = s_gtmain_low_bss + 0xb0\n"
    "\t.globl\tgap_text\ngap_text = s_gtmain_low_bss + 0xc0\n"
    "\t.globl\tg_gtmain_flare_alloc_bitmap\ng_gtmain_flare_alloc_bitmap = s_gtmain_low_bss + 0xd0\n"
    "\t.globl\tg_gtmain_flare_pool\ng_gtmain_flare_pool = s_gtmain_low_bss + 0xe0\n"
    "\t.globl\tg_gtmain_tex_slot_array_ptr\ng_gtmain_tex_slot_array_ptr = s_gtmain_low_bss + 0x10e0\n"
    "\t.globl\tg_gtmain_tex_slot_count\ng_gtmain_tex_slot_count = s_gtmain_low_bss + 0x10e4\n"
    "\t.globl\tg_gtmain_car_engine_inst_ptrs\ng_gtmain_car_engine_inst_ptrs = s_gtmain_low_bss + 0x10e8\n"
    "\t.globl\tg_gtmain_car_engine_inst_ptr_1\ng_gtmain_car_engine_inst_ptr_1 = s_gtmain_low_bss + 0x10ec\n"
    "\t.globl\tg_gtmain_common_inst_bank_hdr\ng_gtmain_common_inst_bank_hdr = s_gtmain_low_bss + 0x10f8\n"
    "\t.globl\tg_gtmain_sfx_entry_table\ng_gtmain_sfx_entry_table = s_gtmain_low_bss + 0x1114\n"
    "\t.globl\tg_gtmain_eu_sfx_entries_ptr\ng_gtmain_eu_sfx_entries_ptr = g_gtmain_sfx_entry_table\n"
    "\t.globl\tg_gtmain_car_engine_inst_buf\ng_gtmain_car_engine_inst_buf = s_gtmain_low_bss + 0x15f8\n"
    "\t.globl\tg_gtmain_car_engine_loaded_ids\ng_gtmain_car_engine_loaded_ids = s_gtmain_low_bss + 0x19f8\n"
    "\t.globl\tg_gtmain_next_menu_screen_ptr\ng_gtmain_next_menu_screen_ptr = s_gtmain_low_bss + 0x1a00\n"
    "\t.globl\tg_gtmain_menu_transition_timer\ng_gtmain_menu_transition_timer = s_gtmain_low_bss + 0x1a04\n"
    "\t.globl\tg_gtmain_menu_transition_phase\ng_gtmain_menu_transition_phase = s_gtmain_low_bss + 0x1a05\n"
    "\t.globl\tg_gtmain_menu_xa_bgm_active\ng_gtmain_menu_xa_bgm_active = s_gtmain_low_bss + 0x1a06\n"
    "\t.globl\tg_gtmain_eu_xa_poll_state\ng_gtmain_eu_xa_poll_state = g_gtmain_menu_xa_bgm_active\n"
    "\t.globl\tmachine_get_state\nmachine_get_state = s_gtmain_low_bss + 0x1a08\n"
    "\t.globl\tg_gtmain_mc_slot_change_active\ng_gtmain_mc_slot_change_active = s_gtmain_low_bss + 0x1a0c\n"
    "\t.globl\tg_gtmain_mc_prompt_active_flag\ng_gtmain_mc_prompt_active_flag = g_gtmain_mc_slot_change_active\n"
    "\t.globl\tg_gtmain_tune_submenu_state\ng_gtmain_tune_submenu_state = s_gtmain_low_bss + 0x1a10\n"
    "\t.globl\tg_gtmain_eu_tune_sub_active\ng_gtmain_eu_tune_sub_active = g_gtmain_tune_submenu_state\n"
    "\t.globl\tg_gtmain_tune_part_preview_style\ng_gtmain_tune_part_preview_style = s_gtmain_low_bss + 0x1a11\n"
    "\t.globl\tg_gtmain_tune_help_text_ptr\ng_gtmain_tune_help_text_ptr = s_gtmain_low_bss + 0x1a14\n"
    "\t.globl\tg_gtmain_tune_part_desc_ptrs\ng_gtmain_tune_part_desc_ptrs = s_gtmain_low_bss + 0x1a18\n"
    "\t.globl\tg_gtmain_tune_part_rows\ng_gtmain_tune_part_rows = s_gtmain_low_bss + 0x1a20\n"
    "\t.globl\tg_gtmain_tune_part_category_id\ng_gtmain_tune_part_category_id = s_gtmain_low_bss + 0x1a80\n"
    "\t.globl\tg_gtmain_eu_tune_category_idx\ng_gtmain_eu_tune_category_idx = g_gtmain_tune_part_category_id\n"
    "\t.globl\tg_gtmain_tune_setup_tab_index\ng_gtmain_tune_setup_tab_index = s_gtmain_low_bss + 0x1a81\n"
    "\t.globl\tg_gtmain_tune_mc_reload_pending\ng_gtmain_tune_mc_reload_pending = s_gtmain_low_bss + 0x1a82\n"
    "\t.globl\tg_gtos_setting_new_slot_idx_eu\ng_gtos_setting_new_slot_idx_eu = s_gtmain_low_bss + 0x1a88\n"
    "\t.globl\tg_gtmain_setting_new_slot_index\ng_gtmain_setting_new_slot_index = g_gtos_setting_new_slot_idx_eu\n"
    "\t.globl\tg_gtos_setting_records_ptr\ng_gtos_setting_records_ptr = s_gtmain_low_bss + 0x1a8c\n"
    "\t.globl\tg_gtmain_setting_file_entries_ptr\ng_gtmain_setting_file_entries_ptr = g_gtos_setting_records_ptr\n"
    "\t.globl\tg_gtos_setting_list_entries_eu\ng_gtos_setting_list_entries_eu = s_gtmain_low_bss + 0x1a90\n"
    "\t.globl\tg_gtmain_setting_list_items_ptr\ng_gtmain_setting_list_items_ptr = g_gtos_setting_list_entries_eu\n"
    "\t.globl\tg_gtos_setting_compat_flags_eu\ng_gtos_setting_compat_flags_eu = s_gtmain_low_bss + 0x1a94\n"
    "\t.globl\tg_gtmain_setting_list_flags_ptr\ng_gtmain_setting_list_flags_ptr = g_gtos_setting_compat_flags_eu\n"
    "\t.globl\tg_gtos_setting_list_ops_eu\ng_gtos_setting_list_ops_eu = s_gtmain_low_bss + 0x1a98\n"
    "\t.globl\tg_gtmain_setting_has_free_slot\ng_gtmain_setting_has_free_slot = g_gtos_setting_list_ops_eu\n"
    "\t.globl\tg_gtos_setting_delete_mode_eu\ng_gtos_setting_delete_mode_eu = s_gtmain_low_bss + 0x1a99\n"
    "\t.globl\tg_gtos_setting_delete_mode\ng_gtos_setting_delete_mode = g_gtos_setting_delete_mode_eu\n"
    "\t.globl\tg_gtmain_setting_list_flag_a\ng_gtmain_setting_list_flag_a = g_gtos_setting_delete_mode_eu\n"
    "\t.globl\tg_gtos_setting_delete_anim\ng_gtos_setting_delete_anim = s_gtmain_low_bss + 0x1a9a\n"
    "\t.globl\tg_gtmain_setting_list_flag_b\ng_gtmain_setting_list_flag_b = g_gtos_setting_delete_anim\n"
    "\t.globl\tg_gtmain_setting_name_input_buf\ng_gtmain_setting_name_input_buf = s_gtmain_low_bss + 0x1aa0\n"
    "\t.globl\tg_gtmain_replay_list_items_ptr\ng_gtmain_replay_list_items_ptr = s_gtmain_low_bss + 0x1ab8\n"
    "\t.globl\tg_gtmain_replay_need_sectors\ng_gtmain_replay_need_sectors = s_gtmain_low_bss + 0x1abc\n"
    "\t.globl\tg_gtos_replay_selected_blocks_eu\ng_gtos_replay_selected_blocks_eu = s_gtmain_low_bss + 0x1abe\n"
    "\t.globl\tg_gtmain_replay_folder_blocks\ng_gtmain_replay_folder_blocks = g_gtos_replay_selected_blocks_eu\n"
    "\t.globl\tg_gtmain_eu_mc_replay_max_blocks\ng_gtmain_eu_mc_replay_max_blocks = s_gtmain_low_bss + 0x1abf\n"
    "\t.globl\tg_gtmain_replay_folder_max_blocks\ng_gtmain_replay_folder_max_blocks = g_gtmain_eu_mc_replay_max_blocks\n"
    "\t.globl\tg_gtmain_replay_title_edited_flag\ng_gtmain_replay_title_edited_flag = s_gtmain_low_bss + 0x1ac0\n"
    "\t.globl\tg_gtmain_replay_list_delete_active\ng_gtmain_replay_list_delete_active = s_gtmain_low_bss + 0x1ac1\n"
    "\t.globl\tg_gtmain_replay_list_delete_pulse\ng_gtmain_replay_list_delete_pulse = s_gtmain_low_bss + 0x1ac2\n"
    "\t.globl\tg_gtmain_replay_list_normal_select\ng_gtmain_replay_list_normal_select = s_gtmain_low_bss + 0x1ac3\n"
    "\t.globl\tg_gtmain_replay_list_dim_slots\ng_gtmain_replay_list_dim_slots = s_gtmain_low_bss + 0x1ac4\n"
    "\t.globl\tg_gtmain_replay_list_delete_timer\ng_gtmain_replay_list_delete_timer = s_gtmain_low_bss + 0x1ac5\n"
    "\t.globl\tg_gtmain_replay_list_selected_idx\ng_gtmain_replay_list_selected_idx = s_gtmain_low_bss + 0x1ac6\n"
    "\t.globl\tg_gtmain_tuning_transition_timer\ng_gtmain_tuning_transition_timer = s_gtmain_low_bss + 0x1ac8\n"
    "\t.globl\tg_gtmain_gap_sector_times\ng_gtmain_gap_sector_times = s_gtmain_low_bss + 0x1acc\n"
    "\t.globl\tg_gtmain_gap_sector_lap_prio\ng_gtmain_gap_sector_lap_prio = s_gtmain_low_bss + 0x1b8c\n"
    "\t.globl\tg_gtmain_gap_sector_write_cnt\ng_gtmain_gap_sector_write_cnt = s_gtmain_low_bss + 0x1bac\n"
    "\t.globl\tg_gtmain_gap_sector_read_idx\ng_gtmain_gap_sector_read_idx = s_gtmain_low_bss + 0x1bcc\n"
    "\t.globl\tg_gtmain_gap_sector_car_ids\ng_gtmain_gap_sector_car_ids = s_gtmain_low_bss + 0x1bec\n"
    "\t.globl\tg_gtmain_cd_stream_ring_ptrs\ng_gtmain_cd_stream_ring_ptrs = s_gtmain_low_bss + 0x1cac\n"
    "\t.globl\tg_gtmain_cd_stream_cur_dst\ng_gtmain_cd_stream_cur_dst = s_gtmain_low_bss + 0x1cb0\n"
    "\t.globl\tg_gtmain_cd_stream_ring_idx\ng_gtmain_cd_stream_ring_idx = s_gtmain_low_bss + 0x1cb4\n"
    "\t.globl\tg_gtmain_cd_stream_buffered_cnt\ng_gtmain_cd_stream_buffered_cnt = s_gtmain_low_bss + 0x1cb8\n"
    "\t.globl\tg_gtmain_cd_stream_rem_sectors\ng_gtmain_cd_stream_rem_sectors = s_gtmain_low_bss + 0x1cbc\n"
    "\t.globl\tg_gtmain_carinf_filename_buf\ng_gtmain_carinf_filename_buf = s_gtmain_low_bss + 0x1cc0\n"
    "\t.globl\tg_gtmain_mc_open_fd\ng_gtmain_mc_open_fd = s_gtmain_low_bss + 0x1cd0\n"
    "\t.globl\tg_gtmain_sprintf_cursor\ng_gtmain_sprintf_cursor = s_gtmain_low_bss + 0x1cd4\n"
    "\t.globl\tg_gtmain_spu_driver_state\ng_gtmain_spu_driver_state = s_gtmain_low_bss + 0x1cd8\n"
    "\t.globl\tg_gtmain_spu_reverb_active\ng_gtmain_spu_reverb_active = s_gtmain_low_bss + 0x1cd9\n"
    "\t.globl\tg_gtmain_spu_reverb_dirty\ng_gtmain_spu_reverb_dirty = s_gtmain_low_bss + 0x1cda\n"
    "\t.globl\tg_gtmain_spu_voice_pool\ng_gtmain_spu_voice_pool = s_gtmain_low_bss + 0x1ce0\n"
    "\t.globl\tg_gtmain_seq_engine_state\ng_gtmain_seq_engine_state = s_gtmain_low_bss + 0x20a8\n"
    "\t.globl\tg_gtmain_seq_engine_tick_rate\ng_gtmain_seq_engine_tick_rate = s_gtmain_low_bss + 0x20ac\n"
#else
    "\t.globl\tg_gtmain_main_vsync_node\ng_gtmain_main_vsync_node = s_gtmain_low_bss + 0x8\n"
    "\t.globl\tg_gtmain_camera_event_frac_q12\ng_gtmain_camera_event_frac_q12 = s_gtmain_low_bss + 0x10\n"
    "\t.globl\tg_gtmain_is_single_race_flag\ng_gtmain_is_single_race_flag = s_gtmain_low_bss + 0x14\n"
    "\t.globl\tg_gtmain_carinf_lookup_buf\ng_gtmain_carinf_lookup_buf = s_gtmain_low_bss + 0x18\n"
    "\t.globl\tg_gtmain_scenario_setup_ptr\ng_gtmain_scenario_setup_ptr = s_gtmain_low_bss + 0x20\n"
    "\t.globl\tg_gtmain_pause_menu_box\ng_gtmain_pause_menu_box = s_gtmain_low_bss + 0x24\n"
    "\t.globl\tg_gtmain_recorded_lap_count\ng_gtmain_recorded_lap_count = s_gtmain_low_bss + 0x2c\n"
    "\t.globl\tg_gtmain_lap_time_text_buf\ng_gtmain_lap_time_text_buf = s_gtmain_low_bss + 0x34\n"
    "\t.globl\tgap_text\ngap_text = s_gtmain_low_bss + 0x44\n"
    "\t.globl\tg_gtmain_flare_alloc_bitmap\ng_gtmain_flare_alloc_bitmap = s_gtmain_low_bss + 0x54\n"
    "\t.globl\tg_gtmain_flare_pool\ng_gtmain_flare_pool = s_gtmain_low_bss + 0x64\n"
    "\t.globl\tg_gtmain_tex_slot_array_ptr\ng_gtmain_tex_slot_array_ptr = s_gtmain_low_bss + 0x1064\n"
    "\t.globl\tg_gtmain_tex_slot_count\ng_gtmain_tex_slot_count = s_gtmain_low_bss + 0x1068\n"
    "\t.globl\tg_gtmain_car_engine_inst_ptrs\ng_gtmain_car_engine_inst_ptrs = s_gtmain_low_bss + 0x106c\n"
    "\t.globl\tg_gtmain_car_engine_inst_ptr_1\ng_gtmain_car_engine_inst_ptr_1 = s_gtmain_low_bss + 0x1070\n"
    "\t.globl\tg_gtmain_common_inst_bank_hdr\ng_gtmain_common_inst_bank_hdr = s_gtmain_low_bss + 0x107c\n"
    "\t.globl\tg_gtmain_sfx_entry_table\ng_gtmain_sfx_entry_table = s_gtmain_low_bss + 0x1098\n"
    "\t.globl\tg_gtmain_car_engine_inst_buf\ng_gtmain_car_engine_inst_buf = s_gtmain_low_bss + 0x157c\n"
    "\t.globl\tg_gtmain_car_engine_loaded_ids\ng_gtmain_car_engine_loaded_ids = s_gtmain_low_bss + 0x197c\n"
    "\t.globl\tg_gtmain_next_menu_screen_ptr\ng_gtmain_next_menu_screen_ptr = s_gtmain_low_bss + 0x1984\n"
    "\t.globl\tg_gtmain_menu_transition_timer\ng_gtmain_menu_transition_timer = s_gtmain_low_bss + 0x1988\n"
    "\t.globl\tg_gtmain_menu_transition_phase\ng_gtmain_menu_transition_phase = s_gtmain_low_bss + 0x1989\n"
    "\t.globl\tg_gtmain_menu_xa_bgm_active\ng_gtmain_menu_xa_bgm_active = s_gtmain_low_bss + 0x198a\n"
    "\t.globl\tmachine_get_state\nmachine_get_state = s_gtmain_low_bss + 0x198c\n"
    "\t.globl\tg_gtmain_mc_slot_change_active\ng_gtmain_mc_slot_change_active = s_gtmain_low_bss + 0x1990\n"
    "\t.globl\tg_gtmain_mc_prompt_active_flag\ng_gtmain_mc_prompt_active_flag = g_gtmain_mc_slot_change_active\n"
    "\t.globl\tg_gtmain_tune_submenu_state\ng_gtmain_tune_submenu_state = s_gtmain_low_bss + 0x1994\n"
    "\t.globl\tg_gtmain_tune_part_preview_style\ng_gtmain_tune_part_preview_style = s_gtmain_low_bss + 0x1995\n"
    "\t.globl\tg_gtmain_tune_help_text_ptr\ng_gtmain_tune_help_text_ptr = s_gtmain_low_bss + 0x1998\n"
    "\t.globl\tg_gtmain_tune_part_desc_ptrs\ng_gtmain_tune_part_desc_ptrs = s_gtmain_low_bss + 0x199c\n"
    "\t.globl\tg_gtmain_tune_part_rows\ng_gtmain_tune_part_rows = s_gtmain_low_bss + 0x19a4\n"
    "\t.globl\tg_gtmain_tune_part_category_id\ng_gtmain_tune_part_category_id = s_gtmain_low_bss + 0x1a04\n"
    "\t.globl\tg_gtmain_tune_setup_tab_index\ng_gtmain_tune_setup_tab_index = s_gtmain_low_bss + 0x1a05\n"
    "\t.globl\tg_gtmain_tune_mc_reload_pending\ng_gtmain_tune_mc_reload_pending = s_gtmain_low_bss + 0x1a06\n"
    "\t.globl\tg_gtos_setting_new_slot_idx\ng_gtos_setting_new_slot_idx = s_gtmain_low_bss + 0x1a0c\n"
    "\t.globl\tg_gtmain_setting_new_slot_index\ng_gtmain_setting_new_slot_index = g_gtos_setting_new_slot_idx\n"
    "\t.globl\tg_gtos_setting_records_ptr\ng_gtos_setting_records_ptr = s_gtmain_low_bss + 0x1a10\n"
    "\t.globl\tg_gtmain_setting_file_entries_ptr\ng_gtmain_setting_file_entries_ptr = g_gtos_setting_records_ptr\n"
    "\t.globl\tg_gtos_setting_menu_entries\ng_gtos_setting_menu_entries = s_gtmain_low_bss + 0x1a14\n"
    "\t.globl\tg_gtmain_setting_list_items_ptr\ng_gtmain_setting_list_items_ptr = g_gtos_setting_menu_entries\n"
    "\t.globl\tg_gtos_setting_entry_flags\ng_gtos_setting_entry_flags = s_gtmain_low_bss + 0x1a18\n"
    "\t.globl\tg_gtmain_setting_list_flags_ptr\ng_gtmain_setting_list_flags_ptr = g_gtos_setting_entry_flags\n"
    "\t.globl\tg_gtos_setting_ui_flags\ng_gtos_setting_ui_flags = s_gtmain_low_bss + 0x1a1c\n"
    "\t.globl\tg_gtmain_setting_has_free_slot\ng_gtmain_setting_has_free_slot = g_gtos_setting_ui_flags\n"
    "\t.globl\tg_gtos_setting_delete_mode\ng_gtos_setting_delete_mode = s_gtmain_low_bss + 0x1a1d\n"
    "\t.globl\tg_gtmain_setting_list_flag_a\ng_gtmain_setting_list_flag_a = g_gtos_setting_delete_mode\n"
    "\t.globl\tg_gtos_setting_delete_anim\ng_gtos_setting_delete_anim = s_gtmain_low_bss + 0x1a1e\n"
    "\t.globl\tg_gtmain_setting_list_flag_b\ng_gtmain_setting_list_flag_b = g_gtos_setting_delete_anim\n"
    "\t.globl\tg_gtmain_setting_name_input_buf\ng_gtmain_setting_name_input_buf = s_gtmain_low_bss + 0x1a24\n"
    "\t.globl\tg_gtmain_replay_list_items_ptr\ng_gtmain_replay_list_items_ptr = s_gtmain_low_bss + 0x1a3c\n"
    "\t.globl\tg_gtmain_replay_need_sectors\ng_gtmain_replay_need_sectors = s_gtmain_low_bss + 0x1a40\n"
    "\t.globl\tg_gtmain_replay_folder_blocks\ng_gtmain_replay_folder_blocks = s_gtmain_low_bss + 0x1a42\n"
    "\t.globl\tg_gtmain_replay_folder_max_blocks\ng_gtmain_replay_folder_max_blocks = s_gtmain_low_bss + 0x1a43\n"
    "\t.globl\tg_gtmain_replay_title_edited_flag\ng_gtmain_replay_title_edited_flag = s_gtmain_low_bss + 0x1a44\n"
    "\t.globl\tg_gtmain_replay_list_delete_active\ng_gtmain_replay_list_delete_active = s_gtmain_low_bss + 0x1a45\n"
    "\t.globl\tg_gtmain_replay_list_delete_pulse\ng_gtmain_replay_list_delete_pulse = s_gtmain_low_bss + 0x1a46\n"
    "\t.globl\tg_gtmain_replay_list_normal_select\ng_gtmain_replay_list_normal_select = s_gtmain_low_bss + 0x1a47\n"
    "\t.globl\tg_gtmain_replay_list_dim_slots\ng_gtmain_replay_list_dim_slots = s_gtmain_low_bss + 0x1a48\n"
    "\t.globl\tg_gtmain_replay_list_delete_timer\ng_gtmain_replay_list_delete_timer = s_gtmain_low_bss + 0x1a49\n"
    "\t.globl\tg_gtmain_replay_list_selected_idx\ng_gtmain_replay_list_selected_idx = s_gtmain_low_bss + 0x1a4a\n"
    "\t.globl\tg_gtmain_tuning_transition_timer\ng_gtmain_tuning_transition_timer = s_gtmain_low_bss + 0x1a4c\n"
    "\t.globl\tg_gtmain_gap_sector_times\ng_gtmain_gap_sector_times = s_gtmain_low_bss + 0x1a50\n"
    "\t.globl\tg_gtmain_gap_sector_lap_prio\ng_gtmain_gap_sector_lap_prio = s_gtmain_low_bss + 0x1b10\n"
    "\t.globl\tg_gtmain_gap_sector_write_cnt\ng_gtmain_gap_sector_write_cnt = s_gtmain_low_bss + 0x1b30\n"
    "\t.globl\tg_gtmain_gap_sector_read_idx\ng_gtmain_gap_sector_read_idx = s_gtmain_low_bss + 0x1b50\n"
    "\t.globl\tg_gtmain_gap_sector_car_ids\ng_gtmain_gap_sector_car_ids = s_gtmain_low_bss + 0x1b70\n"
    "\t.globl\tg_gtmain_cd_stream_ring_ptrs\ng_gtmain_cd_stream_ring_ptrs = s_gtmain_low_bss + 0x1c30\n"
    "\t.globl\tg_gtmain_cd_stream_cur_dst\ng_gtmain_cd_stream_cur_dst = s_gtmain_low_bss + 0x1c34\n"
    "\t.globl\tg_gtmain_cd_stream_ring_idx\ng_gtmain_cd_stream_ring_idx = s_gtmain_low_bss + 0x1c38\n"
    "\t.globl\tg_gtmain_cd_stream_buffered_cnt\ng_gtmain_cd_stream_buffered_cnt = s_gtmain_low_bss + 0x1c3c\n"
    "\t.globl\tg_gtmain_cd_stream_rem_sectors\ng_gtmain_cd_stream_rem_sectors = s_gtmain_low_bss + 0x1c40\n"
    "\t.globl\tg_gtmain_carinf_filename_buf\ng_gtmain_carinf_filename_buf = s_gtmain_low_bss + 0x1c44\n"
    "\t.globl\tg_gtmain_mc_open_fd\ng_gtmain_mc_open_fd = s_gtmain_low_bss + 0x1c54\n"
    "\t.globl\tg_gtmain_sprintf_cursor\ng_gtmain_sprintf_cursor = s_gtmain_low_bss + 0x1c58\n"
    "\t.globl\tg_gtmain_spu_driver_state\ng_gtmain_spu_driver_state = s_gtmain_low_bss + 0x1c5c\n"
    "\t.globl\tg_gtmain_spu_reverb_active\ng_gtmain_spu_reverb_active = s_gtmain_low_bss + 0x1c5d\n"
    "\t.globl\tg_gtmain_spu_reverb_dirty\ng_gtmain_spu_reverb_dirty = s_gtmain_low_bss + 0x1c5e\n"
    "\t.globl\tg_gtmain_spu_voice_pool\ng_gtmain_spu_voice_pool = s_gtmain_low_bss + 0x1c64\n"
    "\t.globl\tg_gtmain_seq_engine_state\ng_gtmain_seq_engine_state = s_gtmain_low_bss + 0x202c\n"
    "\t.globl\tg_gtmain_seq_engine_tick_rate\ng_gtmain_seq_engine_tick_rate = s_gtmain_low_bss + 0x2030\n"
#endif
);
