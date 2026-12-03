/* GTMENU Western high .bss globals. */
#include "bss_layout.h"

struct GtmenuHiBssWest {
    unsigned char bss_padding_1[0xc];
    char g_gtmenu_gtos_player_state[0x3d];
    unsigned char g_gtmenu_lang_unit_mode[0x3];
    char g_gtmenu_save_payload[0x4];
    int g_gtmenu_us_player_credits;
    int g_gtmenu_game_day;
    unsigned char bss_padding_2[0xc];
    unsigned char g_gtmenu_selected_garage_idx[0x2];
    short g_gtmenu_garage_car_count;
    unsigned char g_gtmenu_garage_car_prices[0x190];
    char g_gtmenu_garage_cars[0x2580];
    char g_gtmenu_owned_parts_bitfield[0x428];
    char g_gtmenu_intl_license_times[0x1518];
    unsigned char g_gtmenu_us_cup_results[0x2aac];
    char g_gtmenu_player_records_tail[0xf];
    unsigned char option_bgm_volume[0x1];
    int option_se_volume;
    unsigned char bss_padding_3[0x7c];
    int g_gtmenu_unlock_flags;
    int g_gtmenu_return_entry_mode;
    unsigned char bss_padding_4[0x4];
    struct { int mode; unsigned char pad_tail[0x47e8]; } launch_game_mode;
    char g_gtmenu_us_loc_str_buf[0x1d];
    char g_gtmenu_loc_part_brake_ctrl[0x18];
    char g_gtmenu_loc_part_displacement_up[0x22];
    char g_gtmenu_loc_part_port_polish[0x1d];
    char g_gtmenu_us_loc_mc_checking_str[0x1c];
    char g_gtmenu_us_loc_day_fmt[0x2e];
    char g_gtmenu_loc_champ_info_heading[0x6d];
    char g_gtmenu_loc_part_brakes[0x8];
    char g_gtmenu_loc_part_na_tune[0xf];
    char g_gtmenu_loc_part_clutch[0x26];
    char g_gtmenu_loc_part_turbo[0xf];
    char g_gtmenu_loc_part_suspension[0x38];
    char g_gtmenu_loc_part_tires[0xb];
    char g_gtmenu_loc_spec_labels[0xfd];
    char g_gtmenu_loc_price_label[0x8];
    char g_gtmenu_loc_drivetrain_label[0xb];
    char g_gtmenu_loc_mc_slot1_label[0x15];
    char g_gtmenu_loc_mc_slot2_label[0x15];
    char g_gtmenu_loc_mc_status_ok[0x16];
    char g_gtmenu_loc_mc_status_err[0x17];
    char g_gtmenu_loc_mc_select_gear[0x15];
    char g_gtmenu_loc_mc_select_done[0x16];
    char g_gtmenu_loc_mc_please_wait[0x13];
    char g_gtmenu_loc_mc_to_course_sel[0x1c];
    char g_gtmenu_loc_mc_checking[0x1e];
    char g_gtmenu_loc_mc_not_inserted[0x23];
    char g_gtmenu_loc_mc_comm_failed[0x25];
    char g_gtmenu_loc_mc_unformatted[0x22];
    char g_gtmenu_loc_mc_loading_data[0x1f];
    char g_gtmenu_loc_mc_no_game_data[0x1c];
    char g_gtmenu_loc_mc_load_failed[0x29];
    char g_gtmenu_loc_mc_data_corrupt[0x1c];
    char g_gtmenu_loc_mc_swap_retry_prompt[0x26];
    char g_gtmenu_loc_mc_no_garage_cars[0x3e];
    char g_gtmenu_loc_trans_at_mt_labels[0x16];
    char g_gtmenu_us_loc_nothing_label[0x1c1];
    char g_gtmenu_loc_part_driveshaft[0x1c];
    char g_gtmenu_loc_part_muffler[0x38];
    char g_gtmenu_loc_part_intercooler[0x4b];
    char g_gtmenu_loc_part_computer[0x12];
    char g_gtmenu_loc_part_front_stab[0x14];
    char g_gtmenu_loc_part_rear_stab[0xcb];
    char g_gtmenu_loc_part_transmission[0xf0];
    char g_gtmenu_loc_already_owned_label[0x18];
    char g_gtmenu_loc_power_unit_label[0x6];
    int g_gtmenu_cursor_target_y;
    int g_gtmenu_cursor_cur_x;
    int g_gtmenu_nav_rect_count;
    int g_gtmenu_cursor_cur_y;
    int g_gtmenu_cursor_focused_idx;
    int g_gtmenu_nav_rects;
    int g_gtmenu_cursor_target_x;
    unsigned char bss_padding_5[0x8];
    unsigned char g_gtmenu_browser_config[0x4];
    unsigned char g_gtmenu_gfx_pool_config[0xc];
    unsigned char g_gtmenu_page_screen_cfg[0x4];
    unsigned char g_gtmenu_input_viewport_dims[0x4];
    unsigned char g_gtmenu_page_default_bounds[0x8];
    unsigned char g_gtmenu_page_body_font_cfg[0x8];
    unsigned char g_gtmenu_page_h1_font_size[0x4];
    unsigned char g_gtmenu_page_h2_font_size[0x4];
    unsigned char g_gtmenu_page_h3_font_size[0x4];
    unsigned char g_gtmenu_page_h4_font_size[0x4];
    unsigned char g_gtmenu_page_h5_font_size[0x4];
    short g_gtmenu_page_hr_default_height;
    char g_gtmenu_page_table_defaults[0x2a];
    unsigned char g_gtmenu_bg_img_vram_pos[0x8];
    unsigned char g_gtmenu_inline_img_vram_alloc[0xc];
    unsigned char g_gtmenu_glyph_cache_vram_cfg[0x90];
    char g_gtmenu_gamemode_page_name[0x78];
    char g_gtmenu_nameentry_page_name[0x9c];
    char g_gtmenu_cursor_clip_rects[0x10];
    unsigned char g_gtmenu_cursor_settle_frames[0x2];
    short g_gtmenu_title_idle_frames;
    int g_gtmenu_active_event_handler;
    unsigned char bss_padding_6[0x8];
    short g_gtmenu_prev_page_id;
    short g_gtmenu_cur_maker_id;
    short g_gtmenu_cur_page_id;
    short g_gtmenu_cur_page_sub_id;
    unsigned char bss_padding_7[0x8];
    char g_gtmenu_carinfo_perf_stats[0x70];
    char g_gtmenu_carinfo_car_spec[0x5a];
    short g_gtmenu_carinfo_car_weight;
    unsigned char bss_padding_8[0x130];
    unsigned char g_gtmenu_page_layout[0x4];
    int g_gtmenu_page_doc_list;
    unsigned char g_gtmenu_page_cursor_state[0x2];
    char g_gtmenu_page_cursor_y[0x6];
    char g_gtmenu_page_parse_flags[0x14];
    int g_gtmenu_page_link_color;
    int g_gtmenu_page_alink_color;
    int g_gtmenu_page_vlink_color;
    int g_gtmenu_page_body_text_color;
    int g_gtmenu_page_cur_text_color;
    int g_gtmenu_page_bg_color;
    unsigned char g_gtmenu_page_link_rects[0x8];
    int g_gtmenu_link_group_list;
    int g_gtmenu_link_group_tail;
    int g_gtmenu_nav_rects_built;
    short g_gtmenu_page_font_width;
    unsigned char g_gtmenu_page_font_vmetrics[0x6];
    char g_gtmenu_page_line_margins[0x14];
    void *g_gtmenu_page_pending_bg_node;
    unsigned char g_gtmenu_page_prev_drawn_node[0x4];
    char g_gtmenu_page_last_drawn_nodes[0x1c];
    int g_gtmenu_hovered_link_cmd;
    unsigned char bss_padding_9[0xc];
    void *g_gtmenu_page_active_table_node;
    void *g_gtmenu_page_cell_cursor;
    unsigned char bss_padding_10[0x8];
    unsigned char g_gtmenu_page_table_row_counts[0x38];
    int g_gtmenu_raw_arc_base;
    unsigned char bss_padding_11[0x8];
    unsigned char g_gtmenu_kanji_font_state[0xc];
    unsigned char g_gtmenu_kanji_font_rgb[0x3];
    unsigned char g_gtmenu_kanji_font_gpu_code[0x11];
    char g_gtmenu_ascii_font_state[0x8];
    unsigned short g_gtmenu_ascii_font_base_clut;
    unsigned short g_gtmenu_ascii_font_tpage;
    unsigned char g_gtmenu_ascii_font_color[0x3];
    unsigned char g_gtmenu_ascii_font_gpu_code[0x1];
    unsigned char g_gtmenu_ascii_font_pen_x[0x2];
    unsigned char g_gtmenu_ascii_font_pen_y[0x2];
    void *g_gtmenu_ascii_font_ot_tail;
    unsigned char g_gtmenu_ascii_font_clut[0x2];
    short g_gtmenu_ascii_font_id;
    unsigned char g_gtmenu_ascii_font_cursor_x[0x2];
    unsigned char g_gtmenu_ascii_font_height[0x2];
    char g_gtmenu_jp_carinfo_page2_htm[0x40];
    char g_gtmenu_default_pulse_state[0x4];
    int g_gtmenu_last_html_arc_idx;
    unsigned char bss_padding_12[0x8];
    unsigned char g_gtmenu_bg_tex_state[0x4];
    unsigned char g_gtmenu_bg_tex_rect[0xc];
    unsigned char g_gtmenu_bg_fade_state[0x1];
    unsigned char g_gtmenu_bg_redraw_flag[0xf];
    unsigned char g_gtmenu_cursor_render_state[0x8];
    unsigned char g_gtmenu_cursor_backup_tex[0x4];
    unsigned char g_gtmenu_cursor_backup_y[0x4];
    unsigned char g_gtmenu_cursor_saved_pos[0x8];
    char g_gtmenu_cursor_vis_flags[0x2];
    unsigned char g_gtmenu_cursor_visible;
    unsigned char bss_padding_13[0x1];
    char g_gtmenu_input_repeat_cfg[0x8];
    short g_gtmenu_pointer_x;
    short g_gtmenu_pointer_y;
    unsigned char bss_padding_14[0x8];
    unsigned char g_gtmenu_pointer_min_x[0x2];
    unsigned char g_gtmenu_pointer_min_y[0x2];
    unsigned char g_gtmenu_pointer_max_x[0x2];
    unsigned char g_gtmenu_pointer_max_y[0xa];
    char g_gtmenu_cd_dir_sector_buf[0x800];
    char g_gtmenu_cd_dir_cached_path[0x80];
    int g_gtmenu_pkt_pool_size;
    int g_gtos_gpu_pkt_ptr;
    int g_gtmenu_pkt_end;
    unsigned char bss_padding_15[0x4];
    unsigned char g_gtmenu_pkt_pool_bases[0x8];
    int g_gtmenu_pkt_pool_idx;
    unsigned char bss_padding_16[0x4];
    char g_gtmenu_disp_state[0x57];
    char g_gtmenu_disp_draw0_isbg[0xa9];
    int g_gtmenu_disp_mask_state;
    int g_gtmenu_disp_vsync_mode;
    unsigned int g_gtmenu_cd_read_bytes_rem;
    int g_gtmenu_cd_cur_sector_lba;
    void *g_gtmenu_cd_read_dst_ptr;
    unsigned char bss_padding_17[0x4];
    void *g_gtmenu_cd_last_cmd_param;
    unsigned char g_gtmenu_cd_last_cmd_code;
    unsigned char bss_padding_18[0x3];
    int g_gtmenu_cd_last_status_word;
    unsigned char bss_padding_19[0x4];
    int g_gtmenu_loop_vsync_hook;
    int g_gtmenu_loop_vblank_count;
    void *g_gtmenu_loop_hooks_ptr;
    int g_gtmenu_loop_frame_ticks;
    unsigned char bss_padding_20[0x8];
    unsigned char g_gtmenu_ot_pool[0x14];
    short g_gtmenu_car_file_tpage_limit;
    short g_gtmenu_car_file_clut_limit;
    void *g_gtmenu_car_file_tpages;
    int g_gtmenu_car_file_arc_hdr;
    void *g_gtmenu_car_file_path;
    char g_gtmenu_car_file_arc_lba[0x4];
    void *g_gtmenu_car_file_cluts;
    unsigned char bss_padding_21[0x4];
    unsigned char g_gtmenu_cd_toc_entries[0xd0];
    unsigned char g_gtmenu_mc_bios_events[0x20];
    int g_gtmenu_mc_wait_idle_cb;
    unsigned char bss_padding_22[0xc];
    char g_gtmenu_pad_dma_buf[0x80];
    char g_gtmenu_pad_latched_buf[0x1];
    unsigned char g_gtmenu_pad_latched_type_byte[0x83];
    int g_gtmenu_vsync_session_frames;
    int g_gtmenu_vsync_tick_counter;
    unsigned char bss_padding_23[0x4];
    char g_gtmenu_pad_poll_state[0x60];
};
BSS_ASSERT(sizeof(struct GtmenuHiBssWest) == 0xd01c);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuHiBssWest, g_gtmenu_garage_cars) == 0x1f8);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuHiBssWest, g_gtmenu_intl_license_times) == 0x2ba0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuHiBssWest, g_gtmenu_us_cup_results) == 0x40b8);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuHiBssWest, launch_game_mode) == 0x6c00);

static struct GtmenuHiBssWest s_gtmenu_hi_bss;

asm(
#ifdef VERSION_US
    "\t.globl\tg_gtmenu_gtos_player_state\ng_gtmenu_gtos_player_state = s_gtmenu_hi_bss + 0xc\n"
    "\t.globl\tg_gtmenu_intl_gtos_player_state\ng_gtmenu_intl_gtos_player_state = g_gtmenu_gtos_player_state\n"
    "\t.globl\tg_gtmenu_lang_unit_mode\ng_gtmenu_lang_unit_mode = s_gtmenu_hi_bss + 0x49\n"
    "\t.globl\tg_gtmenu_save_payload\ng_gtmenu_save_payload = s_gtmenu_hi_bss + 0x4c\n"
    "\t.globl\tg_gtmenu_us_save_payload\ng_gtmenu_us_save_payload = g_gtmenu_save_payload\n"
    "\t.globl\tg_gtmenu_us_player_credits\ng_gtmenu_us_player_credits = s_gtmenu_hi_bss + 0x50\n"
    "\t.globl\tg_gtmenu_game_day\ng_gtmenu_game_day = s_gtmenu_hi_bss + 0x54\n"
    "\t.globl\tg_gtmenu_selected_garage_idx\ng_gtmenu_selected_garage_idx = s_gtmenu_hi_bss + 0x64\n"
    "\t.globl\tg_gtmenu_garage_car_count\ng_gtmenu_garage_car_count = s_gtmenu_hi_bss + 0x66\n"
    "\t.globl\tg_gtmenu_garage_car_prices\ng_gtmenu_garage_car_prices = s_gtmenu_hi_bss + 0x68\n"
    "\t.globl\tg_gtmenu_garage_cars\ng_gtmenu_garage_cars = s_gtmenu_hi_bss + 0x1f8\n"
    "\t.globl\tg_gtmenu_owned_parts_bitfield\ng_gtmenu_owned_parts_bitfield = s_gtmenu_hi_bss + 0x2778\n"
    "\t.globl\tg_gtmenu_intl_license_times\ng_gtmenu_intl_license_times = s_gtmenu_hi_bss + 0x2ba0\n"
    "\t.globl\tg_gtmenu_us_cup_results\ng_gtmenu_us_cup_results = s_gtmenu_hi_bss + 0x40b8\n"
    "\t.globl\tg_gtmenu_player_records_tail\ng_gtmenu_player_records_tail = s_gtmenu_hi_bss + 0x6b64\n"
    "\t.globl\toption_bgm_volume\noption_bgm_volume = s_gtmenu_hi_bss + 0x6b73\n"
    "\t.globl\toption_se_volume\noption_se_volume = s_gtmenu_hi_bss + 0x6b74\n"
    "\t.globl\tg_gtmenu_unlock_flags\ng_gtmenu_unlock_flags = s_gtmenu_hi_bss + 0x6bf4\n"
    "\t.globl\tg_gtmenu_return_entry_mode\ng_gtmenu_return_entry_mode = s_gtmenu_hi_bss + 0x6bf8\n"
    "\t.globl\tg_gtmenu_launch_game_mode\ng_gtmenu_launch_game_mode = s_gtmenu_hi_bss + 0x6c00\n"
    "\t.globl\tg_gtmenu_us_loc_str_buf\ng_gtmenu_us_loc_str_buf = s_gtmenu_hi_bss + 0xb3ec\n"
    "\t.globl\tg_gtmenu_eu_loc_str_buf\ng_gtmenu_eu_loc_str_buf = g_gtmenu_us_loc_str_buf\n"
    "\t.globl\tg_gtmenu_loc_part_brake_ctrl\ng_gtmenu_loc_part_brake_ctrl = s_gtmenu_hi_bss + 0xb409\n"
    "\t.globl\tg_gtmenu_loc_part_displacement_up\ng_gtmenu_loc_part_displacement_up = s_gtmenu_hi_bss + 0xb421\n"
    "\t.globl\tg_gtmenu_loc_part_port_polish\ng_gtmenu_loc_part_port_polish = s_gtmenu_hi_bss + 0xb443\n"
    "\t.globl\tg_gtmenu_us_loc_mc_checking_str\ng_gtmenu_us_loc_mc_checking_str = s_gtmenu_hi_bss + 0xb460\n"
    "\t.globl\tg_gtmenu_us_loc_day_fmt\ng_gtmenu_us_loc_day_fmt = s_gtmenu_hi_bss + 0xb47c\n"
    "\t.globl\tg_gtmenu_loc_champ_info_heading\ng_gtmenu_loc_champ_info_heading = s_gtmenu_hi_bss + 0xb4aa\n"
    "\t.globl\tg_gtmenu_loc_part_brakes\ng_gtmenu_loc_part_brakes = s_gtmenu_hi_bss + 0xb517\n"
    "\t.globl\tg_gtmenu_loc_part_na_tune\ng_gtmenu_loc_part_na_tune = s_gtmenu_hi_bss + 0xb51f\n"
    "\t.globl\tg_gtmenu_loc_part_clutch\ng_gtmenu_loc_part_clutch = s_gtmenu_hi_bss + 0xb52e\n"
    "\t.globl\tg_gtmenu_loc_part_turbo\ng_gtmenu_loc_part_turbo = s_gtmenu_hi_bss + 0xb554\n"
    "\t.globl\tg_gtmenu_loc_part_suspension\ng_gtmenu_loc_part_suspension = s_gtmenu_hi_bss + 0xb563\n"
    "\t.globl\tg_gtmenu_loc_part_tires\ng_gtmenu_loc_part_tires = s_gtmenu_hi_bss + 0xb59b\n"
    "\t.globl\tg_gtmenu_loc_spec_labels\ng_gtmenu_loc_spec_labels = s_gtmenu_hi_bss + 0xb5a6\n"
    "\t.globl\tg_gtmenu_loc_price_label\ng_gtmenu_loc_price_label = s_gtmenu_hi_bss + 0xb6a3\n"
    "\t.globl\tg_gtmenu_loc_drivetrain_label\ng_gtmenu_loc_drivetrain_label = s_gtmenu_hi_bss + 0xb6ab\n"
    "\t.globl\tg_gtmenu_loc_mc_slot1_label\ng_gtmenu_loc_mc_slot1_label = s_gtmenu_hi_bss + 0xb6b6\n"
    "\t.globl\tg_gtmenu_loc_mc_slot2_label\ng_gtmenu_loc_mc_slot2_label = s_gtmenu_hi_bss + 0xb6cb\n"
    "\t.globl\tg_gtmenu_loc_mc_status_ok\ng_gtmenu_loc_mc_status_ok = s_gtmenu_hi_bss + 0xb6e0\n"
    "\t.globl\tg_gtmenu_loc_mc_status_err\ng_gtmenu_loc_mc_status_err = s_gtmenu_hi_bss + 0xb6f6\n"
    "\t.globl\tg_gtmenu_loc_mc_select_gear\ng_gtmenu_loc_mc_select_gear = s_gtmenu_hi_bss + 0xb70d\n"
    "\t.globl\tg_gtmenu_loc_mc_select_done\ng_gtmenu_loc_mc_select_done = s_gtmenu_hi_bss + 0xb722\n"
    "\t.globl\tg_gtmenu_loc_mc_please_wait\ng_gtmenu_loc_mc_please_wait = s_gtmenu_hi_bss + 0xb738\n"
    "\t.globl\tg_gtmenu_loc_mc_to_course_sel\ng_gtmenu_loc_mc_to_course_sel = s_gtmenu_hi_bss + 0xb74b\n"
    "\t.globl\tg_gtmenu_loc_mc_checking\ng_gtmenu_loc_mc_checking = s_gtmenu_hi_bss + 0xb767\n"
    "\t.globl\tg_gtmenu_loc_mc_not_inserted\ng_gtmenu_loc_mc_not_inserted = s_gtmenu_hi_bss + 0xb785\n"
    "\t.globl\tg_gtmenu_loc_mc_comm_failed\ng_gtmenu_loc_mc_comm_failed = s_gtmenu_hi_bss + 0xb7a8\n"
    "\t.globl\tg_gtmenu_loc_mc_unformatted\ng_gtmenu_loc_mc_unformatted = s_gtmenu_hi_bss + 0xb7cd\n"
    "\t.globl\tg_gtmenu_loc_mc_loading_data\ng_gtmenu_loc_mc_loading_data = s_gtmenu_hi_bss + 0xb7ef\n"
    "\t.globl\tg_gtmenu_loc_mc_no_game_data\ng_gtmenu_loc_mc_no_game_data = s_gtmenu_hi_bss + 0xb80e\n"
    "\t.globl\tg_gtmenu_loc_mc_load_failed\ng_gtmenu_loc_mc_load_failed = s_gtmenu_hi_bss + 0xb82a\n"
    "\t.globl\tg_gtmenu_loc_mc_data_corrupt\ng_gtmenu_loc_mc_data_corrupt = s_gtmenu_hi_bss + 0xb853\n"
    "\t.globl\tg_gtmenu_loc_mc_swap_retry_prompt\ng_gtmenu_loc_mc_swap_retry_prompt = s_gtmenu_hi_bss + 0xb86f\n"
    "\t.globl\tg_gtmenu_loc_mc_no_garage_cars\ng_gtmenu_loc_mc_no_garage_cars = s_gtmenu_hi_bss + 0xb895\n"
    "\t.globl\tg_gtmenu_loc_trans_at_mt_labels\ng_gtmenu_loc_trans_at_mt_labels = s_gtmenu_hi_bss + 0xb8d3\n"
    "\t.globl\tg_gtmenu_us_loc_nothing_label\ng_gtmenu_us_loc_nothing_label = s_gtmenu_hi_bss + 0xb8e9\n"
    "\t.globl\tg_gtmenu_loc_part_driveshaft\ng_gtmenu_loc_part_driveshaft = s_gtmenu_hi_bss + 0xbaaa\n"
    "\t.globl\tg_gtmenu_loc_part_muffler\ng_gtmenu_loc_part_muffler = s_gtmenu_hi_bss + 0xbac6\n"
    "\t.globl\tg_gtmenu_loc_part_intercooler\ng_gtmenu_loc_part_intercooler = s_gtmenu_hi_bss + 0xbafe\n"
    "\t.globl\tg_gtmenu_loc_part_computer\ng_gtmenu_loc_part_computer = s_gtmenu_hi_bss + 0xbb49\n"
    "\t.globl\tg_gtmenu_loc_part_front_stab\ng_gtmenu_loc_part_front_stab = s_gtmenu_hi_bss + 0xbb5b\n"
    "\t.globl\tg_gtmenu_loc_part_rear_stab\ng_gtmenu_loc_part_rear_stab = s_gtmenu_hi_bss + 0xbb6f\n"
    "\t.globl\tg_gtmenu_loc_part_transmission\ng_gtmenu_loc_part_transmission = s_gtmenu_hi_bss + 0xbc3a\n"
    "\t.globl\tg_gtmenu_loc_already_owned_label\ng_gtmenu_loc_already_owned_label = s_gtmenu_hi_bss + 0xbd2a\n"
    "\t.globl\tg_gtmenu_loc_power_unit_label\ng_gtmenu_loc_power_unit_label = s_gtmenu_hi_bss + 0xbd42\n"
    "\t.globl\tg_gtmenu_cursor_target_y\ng_gtmenu_cursor_target_y = s_gtmenu_hi_bss + 0xbd48\n"
    "\t.globl\tg_gtmenu_cursor_cur_x\ng_gtmenu_cursor_cur_x = s_gtmenu_hi_bss + 0xbd4c\n"
    "\t.globl\tg_gtmenu_nav_rect_count\ng_gtmenu_nav_rect_count = s_gtmenu_hi_bss + 0xbd50\n"
    "\t.globl\tg_gtmenu_cursor_cur_y\ng_gtmenu_cursor_cur_y = s_gtmenu_hi_bss + 0xbd54\n"
    "\t.globl\tg_gtmenu_cursor_focused_idx\ng_gtmenu_cursor_focused_idx = s_gtmenu_hi_bss + 0xbd58\n"
    "\t.globl\tg_gtmenu_nav_rects\ng_gtmenu_nav_rects = s_gtmenu_hi_bss + 0xbd5c\n"
    "\t.globl\tg_gtmenu_cursor_target_x\ng_gtmenu_cursor_target_x = s_gtmenu_hi_bss + 0xbd60\n"
    "\t.globl\tg_gtmenu_browser_config\ng_gtmenu_browser_config = s_gtmenu_hi_bss + 0xbd6c\n"
    "\t.globl\tg_gtmenu_gfx_pool_config\ng_gtmenu_gfx_pool_config = s_gtmenu_hi_bss + 0xbd70\n"
    "\t.globl\tg_gtmenu_page_screen_cfg\ng_gtmenu_page_screen_cfg = s_gtmenu_hi_bss + 0xbd7c\n"
    "\t.globl\tg_gtmenu_input_viewport_dims\ng_gtmenu_input_viewport_dims = s_gtmenu_hi_bss + 0xbd80\n"
    "\t.globl\tg_gtmenu_page_default_bounds\ng_gtmenu_page_default_bounds = s_gtmenu_hi_bss + 0xbd84\n"
    "\t.globl\tg_gtmenu_page_body_font_cfg\ng_gtmenu_page_body_font_cfg = s_gtmenu_hi_bss + 0xbd8c\n"
    "\t.globl\tg_gtmenu_page_h1_font_size\ng_gtmenu_page_h1_font_size = s_gtmenu_hi_bss + 0xbd94\n"
    "\t.globl\tg_gtmenu_page_h2_font_size\ng_gtmenu_page_h2_font_size = s_gtmenu_hi_bss + 0xbd98\n"
    "\t.globl\tg_gtmenu_page_h3_font_size\ng_gtmenu_page_h3_font_size = s_gtmenu_hi_bss + 0xbd9c\n"
    "\t.globl\tg_gtmenu_page_h4_font_size\ng_gtmenu_page_h4_font_size = s_gtmenu_hi_bss + 0xbda0\n"
    "\t.globl\tg_gtmenu_page_h5_font_size\ng_gtmenu_page_h5_font_size = s_gtmenu_hi_bss + 0xbda4\n"
    "\t.globl\tg_gtmenu_page_hr_default_height\ng_gtmenu_page_hr_default_height = s_gtmenu_hi_bss + 0xbda8\n"
    "\t.globl\tg_gtmenu_page_table_defaults\ng_gtmenu_page_table_defaults = s_gtmenu_hi_bss + 0xbdaa\n"
    "\t.globl\tg_gtmenu_bg_img_vram_pos\ng_gtmenu_bg_img_vram_pos = s_gtmenu_hi_bss + 0xbdd4\n"
    "\t.globl\tg_gtmenu_inline_img_vram_alloc\ng_gtmenu_inline_img_vram_alloc = s_gtmenu_hi_bss + 0xbddc\n"
    "\t.globl\tg_gtmenu_glyph_cache_vram_cfg\ng_gtmenu_glyph_cache_vram_cfg = s_gtmenu_hi_bss + 0xbde8\n"
    "\t.globl\tg_gtmenu_gamemode_page_name\ng_gtmenu_gamemode_page_name = s_gtmenu_hi_bss + 0xbe78\n"
    "\t.globl\tg_gtmenu_nameentry_page_name\ng_gtmenu_nameentry_page_name = s_gtmenu_hi_bss + 0xbef0\n"
    "\t.globl\tg_gtmenu_cursor_clip_rects\ng_gtmenu_cursor_clip_rects = s_gtmenu_hi_bss + 0xbf8c\n"
    "\t.globl\tg_gtmenu_us_nav_state\ng_gtmenu_us_nav_state = g_gtmenu_cursor_clip_rects\n"
    "\t.globl\tg_gtmenu_cursor_settle_frames\ng_gtmenu_cursor_settle_frames = s_gtmenu_hi_bss + 0xbf9c\n"
    "\t.globl\tg_gtmenu_title_idle_frames\ng_gtmenu_title_idle_frames = s_gtmenu_hi_bss + 0xbf9e\n"
    "\t.globl\tg_gtmenu_active_event_handler\ng_gtmenu_active_event_handler = s_gtmenu_hi_bss + 0xbfa0\n"
    "\t.globl\tg_gtmenu_us_active_event_handler\ng_gtmenu_us_active_event_handler = g_gtmenu_active_event_handler\n"
    "\t.globl\tg_gtmenu_prev_page_id\ng_gtmenu_prev_page_id = s_gtmenu_hi_bss + 0xbfac\n"
    "\t.globl\tg_gtmenu_cur_maker_id\ng_gtmenu_cur_maker_id = s_gtmenu_hi_bss + 0xbfae\n"
    "\t.globl\tg_gtmenu_cur_page_id\ng_gtmenu_cur_page_id = s_gtmenu_hi_bss + 0xbfb0\n"
    "\t.globl\tg_gtmenu_eu_active_event_handler\ng_gtmenu_eu_active_event_handler = g_gtmenu_cur_page_id\n"
    "\t.globl\tg_gtmenu_cur_page_sub_id\ng_gtmenu_cur_page_sub_id = s_gtmenu_hi_bss + 0xbfb2\n"
    "\t.globl\tg_gtmenu_carinfo_perf_stats\ng_gtmenu_carinfo_perf_stats = s_gtmenu_hi_bss + 0xbfbc\n"
    "\t.globl\tg_gtmenu_carinfo_car_spec\ng_gtmenu_carinfo_car_spec = s_gtmenu_hi_bss + 0xc02c\n"
    "\t.globl\tg_gtmenu_us_carinfo_car_spec\ng_gtmenu_us_carinfo_car_spec = g_gtmenu_carinfo_car_spec\n"
    "\t.globl\tg_gtmenu_carinfo_car_weight\ng_gtmenu_carinfo_car_weight = s_gtmenu_hi_bss + 0xc086\n"
    "\t.globl\tg_gtmenu_page_layout\ng_gtmenu_page_layout = s_gtmenu_hi_bss + 0xc1b8\n"
    "\t.globl\tg_gtmenu_page_doc_list\ng_gtmenu_page_doc_list = s_gtmenu_hi_bss + 0xc1bc\n"
    "\t.globl\tg_gtmenu_page_cursor_state\ng_gtmenu_page_cursor_state = s_gtmenu_hi_bss + 0xc1c0\n"
    "\t.globl\tg_gtmenu_page_cursor_y\ng_gtmenu_page_cursor_y = s_gtmenu_hi_bss + 0xc1c2\n"
    "\t.globl\tg_gtmenu_page_parse_flags\ng_gtmenu_page_parse_flags = s_gtmenu_hi_bss + 0xc1c8\n"
    "\t.globl\tg_gtmenu_page_link_color\ng_gtmenu_page_link_color = s_gtmenu_hi_bss + 0xc1dc\n"
    "\t.globl\tg_gtmenu_page_alink_color\ng_gtmenu_page_alink_color = s_gtmenu_hi_bss + 0xc1e0\n"
    "\t.globl\tg_gtmenu_page_vlink_color\ng_gtmenu_page_vlink_color = s_gtmenu_hi_bss + 0xc1e4\n"
    "\t.globl\tg_gtmenu_page_body_text_color\ng_gtmenu_page_body_text_color = s_gtmenu_hi_bss + 0xc1e8\n"
    "\t.globl\tg_gtmenu_page_cur_text_color\ng_gtmenu_page_cur_text_color = s_gtmenu_hi_bss + 0xc1ec\n"
    "\t.globl\tg_gtmenu_page_bg_color\ng_gtmenu_page_bg_color = s_gtmenu_hi_bss + 0xc1f0\n"
    "\t.globl\tg_gtmenu_page_link_rects\ng_gtmenu_page_link_rects = s_gtmenu_hi_bss + 0xc1f4\n"
    "\t.globl\tg_gtmenu_link_group_list\ng_gtmenu_link_group_list = s_gtmenu_hi_bss + 0xc1fc\n"
    "\t.globl\tg_gtmenu_link_group_tail\ng_gtmenu_link_group_tail = s_gtmenu_hi_bss + 0xc200\n"
    "\t.globl\tg_gtmenu_nav_rects_built\ng_gtmenu_nav_rects_built = s_gtmenu_hi_bss + 0xc204\n"
    "\t.globl\tg_gtmenu_page_font_width\ng_gtmenu_page_font_width = s_gtmenu_hi_bss + 0xc208\n"
    "\t.globl\tg_gtmenu_page_font_vmetrics\ng_gtmenu_page_font_vmetrics = s_gtmenu_hi_bss + 0xc20a\n"
    "\t.globl\tg_gtmenu_page_line_margins\ng_gtmenu_page_line_margins = s_gtmenu_hi_bss + 0xc210\n"
    "\t.globl\tg_gtmenu_page_pending_bg_node\ng_gtmenu_page_pending_bg_node = s_gtmenu_hi_bss + 0xc224\n"
    "\t.globl\tg_gtmenu_page_prev_drawn_node\ng_gtmenu_page_prev_drawn_node = s_gtmenu_hi_bss + 0xc228\n"
    "\t.globl\tg_gtmenu_page_last_drawn_nodes\ng_gtmenu_page_last_drawn_nodes = s_gtmenu_hi_bss + 0xc22c\n"
    "\t.globl\tg_gtmenu_hovered_link_cmd\ng_gtmenu_hovered_link_cmd = s_gtmenu_hi_bss + 0xc248\n"
    "\t.globl\tg_gtmenu_page_active_table_node\ng_gtmenu_page_active_table_node = s_gtmenu_hi_bss + 0xc258\n"
    "\t.globl\tg_gtmenu_page_cell_cursor\ng_gtmenu_page_cell_cursor = s_gtmenu_hi_bss + 0xc25c\n"
    "\t.globl\tg_gtmenu_page_table_row_counts\ng_gtmenu_page_table_row_counts = s_gtmenu_hi_bss + 0xc268\n"
    "\t.globl\tg_gtmenu_raw_arc_base\ng_gtmenu_raw_arc_base = s_gtmenu_hi_bss + 0xc2a0\n"
    "\t.globl\tg_gtmenu_us_raw_arc_base\ng_gtmenu_us_raw_arc_base = g_gtmenu_raw_arc_base\n"
    "\t.globl\tg_gtmenu_kanji_font_state\ng_gtmenu_kanji_font_state = s_gtmenu_hi_bss + 0xc2ac\n"
    "\t.globl\tg_gtmenu_kanji_font_rgb\ng_gtmenu_kanji_font_rgb = s_gtmenu_hi_bss + 0xc2b8\n"
    "\t.globl\tg_gtmenu_kanji_font_gpu_code\ng_gtmenu_kanji_font_gpu_code = s_gtmenu_hi_bss + 0xc2bb\n"
    "\t.globl\tg_gtmenu_ascii_font_state\ng_gtmenu_ascii_font_state = s_gtmenu_hi_bss + 0xc2cc\n"
    "\t.globl\tg_gtmenu_ascii_font_base_clut\ng_gtmenu_ascii_font_base_clut = s_gtmenu_hi_bss + 0xc2d4\n"
    "\t.globl\tg_gtmenu_ascii_font_tpage\ng_gtmenu_ascii_font_tpage = s_gtmenu_hi_bss + 0xc2d6\n"
    "\t.globl\tg_gtmenu_ascii_font_color\ng_gtmenu_ascii_font_color = s_gtmenu_hi_bss + 0xc2d8\n"
    "\t.globl\tg_gtmenu_ascii_font_gpu_code\ng_gtmenu_ascii_font_gpu_code = s_gtmenu_hi_bss + 0xc2db\n"
    "\t.globl\tg_gtmenu_ascii_font_pen_x\ng_gtmenu_ascii_font_pen_x = s_gtmenu_hi_bss + 0xc2dc\n"
    "\t.globl\tg_gtmenu_ascii_font_pen_y\ng_gtmenu_ascii_font_pen_y = s_gtmenu_hi_bss + 0xc2de\n"
    "\t.globl\tg_gtmenu_ascii_font_ot_tail\ng_gtmenu_ascii_font_ot_tail = s_gtmenu_hi_bss + 0xc2e0\n"
    "\t.globl\tg_gtmenu_ascii_font_clut\ng_gtmenu_ascii_font_clut = s_gtmenu_hi_bss + 0xc2e4\n"
    "\t.globl\tg_gtmenu_ascii_font_id\ng_gtmenu_ascii_font_id = s_gtmenu_hi_bss + 0xc2e6\n"
    "\t.globl\tg_gtmenu_ascii_font_cursor_x\ng_gtmenu_ascii_font_cursor_x = s_gtmenu_hi_bss + 0xc2e8\n"
    "\t.globl\tg_gtmenu_ascii_font_height\ng_gtmenu_ascii_font_height = s_gtmenu_hi_bss + 0xc2ea\n"
    "\t.globl\tg_gtmenu_jp_carinfo_page2_htm\ng_gtmenu_jp_carinfo_page2_htm = s_gtmenu_hi_bss + 0xc2ec\n"
    "\t.globl\tg_gtmenu_us_carinfo_page2_name\ng_gtmenu_us_carinfo_page2_name = g_gtmenu_jp_carinfo_page2_htm\n"
    "\t.globl\tg_gtmenu_default_pulse_state\ng_gtmenu_default_pulse_state = s_gtmenu_hi_bss + 0xc32c\n"
    "\t.globl\tg_gtmenu_last_html_arc_idx\ng_gtmenu_last_html_arc_idx = s_gtmenu_hi_bss + 0xc330\n"
    "\t.globl\tg_gtmenu_bg_tex_state\ng_gtmenu_bg_tex_state = s_gtmenu_hi_bss + 0xc33c\n"
    "\t.globl\tg_gtmenu_bg_tex_rect\ng_gtmenu_bg_tex_rect = s_gtmenu_hi_bss + 0xc340\n"
    "\t.globl\tg_gtmenu_bg_fade_state\ng_gtmenu_bg_fade_state = s_gtmenu_hi_bss + 0xc34c\n"
    "\t.globl\tg_gtmenu_bg_redraw_flag\ng_gtmenu_bg_redraw_flag = s_gtmenu_hi_bss + 0xc34d\n"
    "\t.globl\tg_gtmenu_cursor_render_state\ng_gtmenu_cursor_render_state = s_gtmenu_hi_bss + 0xc35c\n"
    "\t.globl\tg_gtmenu_cursor_backup_tex\ng_gtmenu_cursor_backup_tex = s_gtmenu_hi_bss + 0xc364\n"
    "\t.globl\tg_gtmenu_cursor_backup_y\ng_gtmenu_cursor_backup_y = s_gtmenu_hi_bss + 0xc368\n"
    "\t.globl\tg_gtmenu_cursor_saved_pos\ng_gtmenu_cursor_saved_pos = s_gtmenu_hi_bss + 0xc36c\n"
    "\t.globl\tg_gtmenu_cursor_vis_flags\ng_gtmenu_cursor_vis_flags = s_gtmenu_hi_bss + 0xc374\n"
    "\t.globl\tg_gtmenu_cursor_visible\ng_gtmenu_cursor_visible = s_gtmenu_hi_bss + 0xc376\n"
    "\t.globl\tg_gtmenu_input_repeat_cfg\ng_gtmenu_input_repeat_cfg = s_gtmenu_hi_bss + 0xc378\n"
    "\t.globl\tg_gtmenu_pointer_x\ng_gtmenu_pointer_x = s_gtmenu_hi_bss + 0xc380\n"
    "\t.globl\tg_gtmenu_us_pointer_x\ng_gtmenu_us_pointer_x = g_gtmenu_pointer_x\n"
    "\t.globl\tg_gtmenu_pointer_y\ng_gtmenu_pointer_y = s_gtmenu_hi_bss + 0xc382\n"
    "\t.globl\tg_gtmenu_us_pointer_y\ng_gtmenu_us_pointer_y = g_gtmenu_pointer_y\n"
    "\t.globl\tg_gtmenu_pointer_min_x\ng_gtmenu_pointer_min_x = s_gtmenu_hi_bss + 0xc38c\n"
    "\t.globl\tg_gtmenu_pointer_min_y\ng_gtmenu_pointer_min_y = s_gtmenu_hi_bss + 0xc38e\n"
    "\t.globl\tg_gtmenu_pointer_max_x\ng_gtmenu_pointer_max_x = s_gtmenu_hi_bss + 0xc390\n"
    "\t.globl\tg_gtmenu_pointer_max_y\ng_gtmenu_pointer_max_y = s_gtmenu_hi_bss + 0xc392\n"
    "\t.globl\tg_gtmenu_cd_dir_sector_buf\ng_gtmenu_cd_dir_sector_buf = s_gtmenu_hi_bss + 0xc39c\n"
    "\t.globl\tg_gtmenu_cd_dir_cached_path\ng_gtmenu_cd_dir_cached_path = s_gtmenu_hi_bss + 0xcb9c\n"
    "\t.globl\tg_gtmenu_pkt_pool_size\ng_gtmenu_pkt_pool_size = s_gtmenu_hi_bss + 0xcc1c\n"
    "\t.globl\tg_gtos_gpu_pkt_ptr\ng_gtos_gpu_pkt_ptr = s_gtmenu_hi_bss + 0xcc20\n"
    "\t.globl\tg_gtmenu_pkt_ptr\ng_gtmenu_pkt_ptr = g_gtos_gpu_pkt_ptr\n"
    "\t.globl\tg_gtmenu_pkt_end\ng_gtmenu_pkt_end = s_gtmenu_hi_bss + 0xcc24\n"
    "\t.globl\tg_gtmenu_pkt_pool_bases\ng_gtmenu_pkt_pool_bases = s_gtmenu_hi_bss + 0xcc2c\n"
    "\t.globl\tg_gtmenu_pkt_pool_idx\ng_gtmenu_pkt_pool_idx = s_gtmenu_hi_bss + 0xcc34\n"
    "\t.globl\tg_gtmenu_disp_state\ng_gtmenu_disp_state = s_gtmenu_hi_bss + 0xcc3c\n"
    "\t.globl\tg_gtmenu_disp_draw0_isbg\ng_gtmenu_disp_draw0_isbg = s_gtmenu_hi_bss + 0xcc93\n"
    "\t.globl\tg_gtmenu_disp_mask_state\ng_gtmenu_disp_mask_state = s_gtmenu_hi_bss + 0xcd3c\n"
    "\t.globl\tg_gtmenu_disp_vsync_mode\ng_gtmenu_disp_vsync_mode = s_gtmenu_hi_bss + 0xcd40\n"
    "\t.globl\tg_gtmenu_cd_read_bytes_rem\ng_gtmenu_cd_read_bytes_rem = s_gtmenu_hi_bss + 0xcd44\n"
    "\t.globl\tg_gtmenu_cd_cur_sector_lba\ng_gtmenu_cd_cur_sector_lba = s_gtmenu_hi_bss + 0xcd48\n"
    "\t.globl\tg_gtmenu_cd_read_dst_ptr\ng_gtmenu_cd_read_dst_ptr = s_gtmenu_hi_bss + 0xcd4c\n"
    "\t.globl\tg_gtmenu_cd_last_cmd_param\ng_gtmenu_cd_last_cmd_param = s_gtmenu_hi_bss + 0xcd54\n"
    "\t.globl\tg_gtmenu_cd_last_cmd_code\ng_gtmenu_cd_last_cmd_code = s_gtmenu_hi_bss + 0xcd58\n"
    "\t.globl\tg_gtmenu_cd_last_status_word\ng_gtmenu_cd_last_status_word = s_gtmenu_hi_bss + 0xcd5c\n"
    "\t.globl\tg_gtmenu_loop_vsync_hook\ng_gtmenu_loop_vsync_hook = s_gtmenu_hi_bss + 0xcd64\n"
    "\t.globl\tg_gtmenu_loop_vblank_count\ng_gtmenu_loop_vblank_count = s_gtmenu_hi_bss + 0xcd68\n"
    "\t.globl\tg_gtmenu_loop_hooks_ptr\ng_gtmenu_loop_hooks_ptr = s_gtmenu_hi_bss + 0xcd6c\n"
    "\t.globl\tg_gtmenu_loop_frame_ticks\ng_gtmenu_loop_frame_ticks = s_gtmenu_hi_bss + 0xcd70\n"
    "\t.globl\tg_gtmenu_ot_pool\ng_gtmenu_ot_pool = s_gtmenu_hi_bss + 0xcd7c\n"
    "\t.globl\tg_gtmenu_car_file_tpage_limit\ng_gtmenu_car_file_tpage_limit = s_gtmenu_hi_bss + 0xcd90\n"
    "\t.globl\tg_gtmain_car_loader_tex_limit\ng_gtmain_car_loader_tex_limit = g_gtmenu_car_file_tpage_limit\n"
    "\t.globl\tg_gtmenu_car_file_clut_limit\ng_gtmenu_car_file_clut_limit = s_gtmenu_hi_bss + 0xcd92\n"
    "\t.globl\tg_gtmain_car_loader_pal_limit\ng_gtmain_car_loader_pal_limit = g_gtmenu_car_file_clut_limit\n"
    "\t.globl\tg_gtmenu_car_file_tpages\ng_gtmenu_car_file_tpages = s_gtmenu_hi_bss + 0xcd94\n"
    "\t.globl\tg_gtmenu_car_file_arc_hdr\ng_gtmenu_car_file_arc_hdr = s_gtmenu_hi_bss + 0xcd98\n"
    "\t.globl\tg_gtmenu_car_file_path\ng_gtmenu_car_file_path = s_gtmenu_hi_bss + 0xcd9c\n"
    "\t.globl\tg_gtmenu_car_file_arc_lba\ng_gtmenu_car_file_arc_lba = s_gtmenu_hi_bss + 0xcda0\n"
    "\t.globl\tg_gtmenu_car_file_cluts\ng_gtmenu_car_file_cluts = s_gtmenu_hi_bss + 0xcda4\n"
    "\t.globl\tg_gtmenu_cd_toc_entries\ng_gtmenu_cd_toc_entries = s_gtmenu_hi_bss + 0xcdac\n"
    "\t.globl\tg_gtmenu_mc_bios_events\ng_gtmenu_mc_bios_events = s_gtmenu_hi_bss + 0xce7c\n"
    "\t.globl\tg_gtmenu_mc_wait_idle_cb\ng_gtmenu_mc_wait_idle_cb = s_gtmenu_hi_bss + 0xce9c\n"
    "\t.globl\tg_gtmenu_pad_dma_buf\ng_gtmenu_pad_dma_buf = s_gtmenu_hi_bss + 0xceac\n"
    "\t.globl\tg_gtmenu_pad_latched_buf\ng_gtmenu_pad_latched_buf = s_gtmenu_hi_bss + 0xcf2c\n"
    "\t.globl\tg_gtmenu_pad_latched_type_byte\ng_gtmenu_pad_latched_type_byte = s_gtmenu_hi_bss + 0xcf2d\n"
    "\t.globl\tg_gtmenu_vsync_session_frames\ng_gtmenu_vsync_session_frames = s_gtmenu_hi_bss + 0xcfb0\n"
    "\t.globl\tg_gtmenu_vsync_tick_counter\ng_gtmenu_vsync_tick_counter = s_gtmenu_hi_bss + 0xcfb4\n"
    "\t.globl\tg_gtmenu_pad_poll_state\ng_gtmenu_pad_poll_state = s_gtmenu_hi_bss + 0xcfbc\n"
#else
    "\t.globl\tg_gtmenu_gtos_player_state\ng_gtmenu_gtos_player_state = s_gtmenu_hi_bss + 0xc\n"
    "\t.globl\tg_gtmenu_intl_gtos_player_state\ng_gtmenu_intl_gtos_player_state = g_gtmenu_gtos_player_state\n"
    "\t.globl\tg_gtmenu_lang_unit_mode\ng_gtmenu_lang_unit_mode = s_gtmenu_hi_bss + 0x49\n"
    "\t.globl\tg_gtmenu_save_payload\ng_gtmenu_save_payload = s_gtmenu_hi_bss + 0x4c\n"
    "\t.globl\tg_gtmenu_player_credits\ng_gtmenu_player_credits = s_gtmenu_hi_bss + 0x50\n"
    "\t.globl\tg_gtmenu_game_day\ng_gtmenu_game_day = s_gtmenu_hi_bss + 0x54\n"
    "\t.globl\tg_gtmenu_selected_garage_idx\ng_gtmenu_selected_garage_idx = s_gtmenu_hi_bss + 0x64\n"
    "\t.globl\tg_gtmenu_garage_car_count\ng_gtmenu_garage_car_count = s_gtmenu_hi_bss + 0x66\n"
    "\t.globl\tg_gtmenu_garage_car_prices\ng_gtmenu_garage_car_prices = s_gtmenu_hi_bss + 0x68\n"
    "\t.globl\tg_gtmenu_garage_cars\ng_gtmenu_garage_cars = s_gtmenu_hi_bss + 0x1f8\n"
    "\t.globl\tg_gtmenu_owned_parts_bitfield\ng_gtmenu_owned_parts_bitfield = s_gtmenu_hi_bss + 0x2778\n"
    "\t.globl\tg_gtmenu_intl_license_times\ng_gtmenu_intl_license_times = s_gtmenu_hi_bss + 0x2ba0\n"
    "\t.globl\tg_gtmenu_eu_cup_results\ng_gtmenu_eu_cup_results = s_gtmenu_hi_bss + 0x40b8\n"
    "\t.globl\tg_gtmenu_player_records_tail\ng_gtmenu_player_records_tail = s_gtmenu_hi_bss + 0x6b64\n"
    "\t.globl\toption_bgm_volume\noption_bgm_volume = s_gtmenu_hi_bss + 0x6b73\n"
    "\t.globl\toption_se_volume\noption_se_volume = s_gtmenu_hi_bss + 0x6b74\n"
    "\t.globl\tg_gtmenu_unlock_flags\ng_gtmenu_unlock_flags = s_gtmenu_hi_bss + 0x6bf4\n"
    "\t.globl\tg_gtmenu_return_entry_mode\ng_gtmenu_return_entry_mode = s_gtmenu_hi_bss + 0x6bf8\n"
    "\t.globl\tg_gtmenu_launch_game_mode\ng_gtmenu_launch_game_mode = s_gtmenu_hi_bss + 0x6c00\n"
    "\t.globl\tg_gtmenu_us_loc_str_buf\ng_gtmenu_us_loc_str_buf = s_gtmenu_hi_bss + 0xb3ec\n"
    "\t.globl\tg_gtmenu_eu_loc_str_buf\ng_gtmenu_eu_loc_str_buf = g_gtmenu_us_loc_str_buf\n"
    "\t.globl\tg_gtmenu_loc_part_brake_ctrl\ng_gtmenu_loc_part_brake_ctrl = s_gtmenu_hi_bss + 0xb409\n"
    "\t.globl\tg_gtmenu_loc_part_displacement_up\ng_gtmenu_loc_part_displacement_up = s_gtmenu_hi_bss + 0xb421\n"
    "\t.globl\tg_gtmenu_loc_part_port_polish\ng_gtmenu_loc_part_port_polish = s_gtmenu_hi_bss + 0xb443\n"
    "\t.globl\tg_gtmenu_us_loc_mc_checking_str\ng_gtmenu_us_loc_mc_checking_str = s_gtmenu_hi_bss + 0xb460\n"
    "\t.globl\tg_gtmenu_eu_loc_mc_checking_str\ng_gtmenu_eu_loc_mc_checking_str = g_gtmenu_us_loc_mc_checking_str\n"
    "\t.globl\tg_gtmenu_eu_loc_day_fmt\ng_gtmenu_eu_loc_day_fmt = s_gtmenu_hi_bss + 0xb47c\n"
    "\t.globl\tg_gtmenu_loc_champ_info_heading\ng_gtmenu_loc_champ_info_heading = s_gtmenu_hi_bss + 0xb4aa\n"
    "\t.globl\tg_gtmenu_loc_part_brakes\ng_gtmenu_loc_part_brakes = s_gtmenu_hi_bss + 0xb517\n"
    "\t.globl\tg_gtmenu_loc_part_na_tune\ng_gtmenu_loc_part_na_tune = s_gtmenu_hi_bss + 0xb51f\n"
    "\t.globl\tg_gtmenu_loc_part_clutch\ng_gtmenu_loc_part_clutch = s_gtmenu_hi_bss + 0xb52e\n"
    "\t.globl\tg_gtmenu_loc_part_turbo\ng_gtmenu_loc_part_turbo = s_gtmenu_hi_bss + 0xb554\n"
    "\t.globl\tg_gtmenu_loc_part_suspension\ng_gtmenu_loc_part_suspension = s_gtmenu_hi_bss + 0xb563\n"
    "\t.globl\tg_gtmenu_loc_part_tires\ng_gtmenu_loc_part_tires = s_gtmenu_hi_bss + 0xb59b\n"
    "\t.globl\tg_gtmenu_loc_spec_labels\ng_gtmenu_loc_spec_labels = s_gtmenu_hi_bss + 0xb5a6\n"
    "\t.globl\tg_gtmenu_loc_price_label\ng_gtmenu_loc_price_label = s_gtmenu_hi_bss + 0xb6a3\n"
    "\t.globl\tg_gtmenu_loc_drivetrain_label\ng_gtmenu_loc_drivetrain_label = s_gtmenu_hi_bss + 0xb6ab\n"
    "\t.globl\tg_gtmenu_loc_mc_slot1_label\ng_gtmenu_loc_mc_slot1_label = s_gtmenu_hi_bss + 0xb6b6\n"
    "\t.globl\tg_gtmenu_loc_mc_slot2_label\ng_gtmenu_loc_mc_slot2_label = s_gtmenu_hi_bss + 0xb6cb\n"
    "\t.globl\tg_gtmenu_loc_mc_status_ok\ng_gtmenu_loc_mc_status_ok = s_gtmenu_hi_bss + 0xb6e0\n"
    "\t.globl\tg_gtmenu_loc_mc_status_err\ng_gtmenu_loc_mc_status_err = s_gtmenu_hi_bss + 0xb6f6\n"
    "\t.globl\tg_gtmenu_loc_mc_select_gear\ng_gtmenu_loc_mc_select_gear = s_gtmenu_hi_bss + 0xb70d\n"
    "\t.globl\tg_gtmenu_loc_mc_select_done\ng_gtmenu_loc_mc_select_done = s_gtmenu_hi_bss + 0xb722\n"
    "\t.globl\tg_gtmenu_loc_mc_please_wait\ng_gtmenu_loc_mc_please_wait = s_gtmenu_hi_bss + 0xb738\n"
    "\t.globl\tg_gtmenu_loc_mc_to_course_sel\ng_gtmenu_loc_mc_to_course_sel = s_gtmenu_hi_bss + 0xb74b\n"
    "\t.globl\tg_gtmenu_loc_mc_checking\ng_gtmenu_loc_mc_checking = s_gtmenu_hi_bss + 0xb767\n"
    "\t.globl\tg_gtmenu_loc_mc_not_inserted\ng_gtmenu_loc_mc_not_inserted = s_gtmenu_hi_bss + 0xb785\n"
    "\t.globl\tg_gtmenu_loc_mc_comm_failed\ng_gtmenu_loc_mc_comm_failed = s_gtmenu_hi_bss + 0xb7a8\n"
    "\t.globl\tg_gtmenu_loc_mc_unformatted\ng_gtmenu_loc_mc_unformatted = s_gtmenu_hi_bss + 0xb7cd\n"
    "\t.globl\tg_gtmenu_loc_mc_loading_data\ng_gtmenu_loc_mc_loading_data = s_gtmenu_hi_bss + 0xb7ef\n"
    "\t.globl\tg_gtmenu_loc_mc_no_game_data\ng_gtmenu_loc_mc_no_game_data = s_gtmenu_hi_bss + 0xb80e\n"
    "\t.globl\tg_gtmenu_loc_mc_load_failed\ng_gtmenu_loc_mc_load_failed = s_gtmenu_hi_bss + 0xb82a\n"
    "\t.globl\tg_gtmenu_loc_mc_data_corrupt\ng_gtmenu_loc_mc_data_corrupt = s_gtmenu_hi_bss + 0xb853\n"
    "\t.globl\tg_gtmenu_loc_mc_swap_retry_prompt\ng_gtmenu_loc_mc_swap_retry_prompt = s_gtmenu_hi_bss + 0xb86f\n"
    "\t.globl\tg_gtmenu_loc_mc_no_garage_cars\ng_gtmenu_loc_mc_no_garage_cars = s_gtmenu_hi_bss + 0xb895\n"
    "\t.globl\tg_gtmenu_loc_trans_at_mt_labels\ng_gtmenu_loc_trans_at_mt_labels = s_gtmenu_hi_bss + 0xb8d3\n"
    "\t.globl\tg_gtmenu_eu_loc_nothing_label\ng_gtmenu_eu_loc_nothing_label = s_gtmenu_hi_bss + 0xb8e9\n"
    "\t.globl\tg_gtmenu_loc_part_driveshaft\ng_gtmenu_loc_part_driveshaft = s_gtmenu_hi_bss + 0xbaaa\n"
    "\t.globl\tg_gtmenu_loc_part_muffler\ng_gtmenu_loc_part_muffler = s_gtmenu_hi_bss + 0xbac6\n"
    "\t.globl\tg_gtmenu_loc_part_intercooler\ng_gtmenu_loc_part_intercooler = s_gtmenu_hi_bss + 0xbafe\n"
    "\t.globl\tg_gtmenu_loc_part_computer\ng_gtmenu_loc_part_computer = s_gtmenu_hi_bss + 0xbb49\n"
    "\t.globl\tg_gtmenu_loc_part_front_stab\ng_gtmenu_loc_part_front_stab = s_gtmenu_hi_bss + 0xbb5b\n"
    "\t.globl\tg_gtmenu_loc_part_rear_stab\ng_gtmenu_loc_part_rear_stab = s_gtmenu_hi_bss + 0xbb6f\n"
    "\t.globl\tg_gtmenu_loc_part_transmission\ng_gtmenu_loc_part_transmission = s_gtmenu_hi_bss + 0xbc3a\n"
    "\t.globl\tg_gtmenu_loc_already_owned_label\ng_gtmenu_loc_already_owned_label = s_gtmenu_hi_bss + 0xbd2a\n"
    "\t.globl\tg_gtmenu_loc_power_unit_label\ng_gtmenu_loc_power_unit_label = s_gtmenu_hi_bss + 0xbd42\n"
    "\t.globl\tg_gtmenu_cursor_target_y\ng_gtmenu_cursor_target_y = s_gtmenu_hi_bss + 0xbd48\n"
    "\t.globl\tg_gtmenu_cursor_cur_x\ng_gtmenu_cursor_cur_x = s_gtmenu_hi_bss + 0xbd4c\n"
    "\t.globl\tg_gtmenu_nav_rect_count\ng_gtmenu_nav_rect_count = s_gtmenu_hi_bss + 0xbd50\n"
    "\t.globl\tg_gtmenu_cursor_cur_y\ng_gtmenu_cursor_cur_y = s_gtmenu_hi_bss + 0xbd54\n"
    "\t.globl\tg_gtmenu_cursor_focused_idx\ng_gtmenu_cursor_focused_idx = s_gtmenu_hi_bss + 0xbd58\n"
    "\t.globl\tg_gtmenu_nav_rects\ng_gtmenu_nav_rects = s_gtmenu_hi_bss + 0xbd5c\n"
    "\t.globl\tg_gtmenu_cursor_target_x\ng_gtmenu_cursor_target_x = s_gtmenu_hi_bss + 0xbd60\n"
    "\t.globl\tg_gtmenu_browser_config\ng_gtmenu_browser_config = s_gtmenu_hi_bss + 0xbd6c\n"
    "\t.globl\tg_gtmenu_gfx_pool_config\ng_gtmenu_gfx_pool_config = s_gtmenu_hi_bss + 0xbd70\n"
    "\t.globl\tg_gtmenu_page_screen_cfg\ng_gtmenu_page_screen_cfg = s_gtmenu_hi_bss + 0xbd7c\n"
    "\t.globl\tg_gtmenu_input_viewport_dims\ng_gtmenu_input_viewport_dims = s_gtmenu_hi_bss + 0xbd80\n"
    "\t.globl\tg_gtmenu_page_default_bounds\ng_gtmenu_page_default_bounds = s_gtmenu_hi_bss + 0xbd84\n"
    "\t.globl\tg_gtmenu_page_body_font_cfg\ng_gtmenu_page_body_font_cfg = s_gtmenu_hi_bss + 0xbd8c\n"
    "\t.globl\tg_gtmenu_page_h1_font_size\ng_gtmenu_page_h1_font_size = s_gtmenu_hi_bss + 0xbd94\n"
    "\t.globl\tg_gtmenu_page_h2_font_size\ng_gtmenu_page_h2_font_size = s_gtmenu_hi_bss + 0xbd98\n"
    "\t.globl\tg_gtmenu_page_h3_font_size\ng_gtmenu_page_h3_font_size = s_gtmenu_hi_bss + 0xbd9c\n"
    "\t.globl\tg_gtmenu_page_h4_font_size\ng_gtmenu_page_h4_font_size = s_gtmenu_hi_bss + 0xbda0\n"
    "\t.globl\tg_gtmenu_page_h5_font_size\ng_gtmenu_page_h5_font_size = s_gtmenu_hi_bss + 0xbda4\n"
    "\t.globl\tg_gtmenu_page_hr_default_height\ng_gtmenu_page_hr_default_height = s_gtmenu_hi_bss + 0xbda8\n"
    "\t.globl\tg_gtmenu_page_table_defaults\ng_gtmenu_page_table_defaults = s_gtmenu_hi_bss + 0xbdaa\n"
    "\t.globl\tg_gtmenu_bg_img_vram_pos\ng_gtmenu_bg_img_vram_pos = s_gtmenu_hi_bss + 0xbdd4\n"
    "\t.globl\tg_gtmenu_inline_img_vram_alloc\ng_gtmenu_inline_img_vram_alloc = s_gtmenu_hi_bss + 0xbddc\n"
    "\t.globl\tg_gtmenu_glyph_cache_vram_cfg\ng_gtmenu_glyph_cache_vram_cfg = s_gtmenu_hi_bss + 0xbde8\n"
    "\t.globl\tg_gtmenu_gamemode_page_name\ng_gtmenu_gamemode_page_name = s_gtmenu_hi_bss + 0xbe78\n"
    "\t.globl\tg_gtmenu_nameentry_page_name\ng_gtmenu_nameentry_page_name = s_gtmenu_hi_bss + 0xbef0\n"
    "\t.globl\tg_gtmenu_cursor_clip_rects\ng_gtmenu_cursor_clip_rects = s_gtmenu_hi_bss + 0xbf8c\n"
    "\t.globl\tg_gtmenu_us_nav_state\ng_gtmenu_us_nav_state = g_gtmenu_cursor_clip_rects\n"
    "\t.globl\tg_gtmenu_cursor_settle_frames\ng_gtmenu_cursor_settle_frames = s_gtmenu_hi_bss + 0xbf9c\n"
    "\t.globl\tg_gtmenu_title_idle_frames\ng_gtmenu_title_idle_frames = s_gtmenu_hi_bss + 0xbf9e\n"
    "\t.globl\tg_gtmenu_active_event_handler\ng_gtmenu_active_event_handler = s_gtmenu_hi_bss + 0xbfa0\n"
    "\t.globl\tg_gtmenu_us_active_event_handler\ng_gtmenu_us_active_event_handler = g_gtmenu_active_event_handler\n"
    "\t.globl\tg_gtmenu_eu_active_event_handler\ng_gtmenu_eu_active_event_handler = g_gtmenu_active_event_handler\n"
    "\t.globl\tg_gtmenu_prev_page_id\ng_gtmenu_prev_page_id = s_gtmenu_hi_bss + 0xbfac\n"
    "\t.globl\tg_gtmenu_eu_prev_page_id\ng_gtmenu_eu_prev_page_id = g_gtmenu_prev_page_id\n"
    "\t.globl\tg_gtmenu_cur_maker_id\ng_gtmenu_cur_maker_id = s_gtmenu_hi_bss + 0xbfae\n"
    "\t.globl\tg_gtmenu_cur_page_id\ng_gtmenu_cur_page_id = s_gtmenu_hi_bss + 0xbfb0\n"
    "\t.globl\tg_gtmenu_eu_cur_page_id\ng_gtmenu_eu_cur_page_id = g_gtmenu_cur_page_id\n"
    "\t.globl\tg_gtmenu_cur_page_sub_id\ng_gtmenu_cur_page_sub_id = s_gtmenu_hi_bss + 0xbfb2\n"
    "\t.globl\tg_gtmenu_carinfo_perf_stats\ng_gtmenu_carinfo_perf_stats = s_gtmenu_hi_bss + 0xbfbc\n"
    "\t.globl\tg_gtmenu_carinfo_car_spec\ng_gtmenu_carinfo_car_spec = s_gtmenu_hi_bss + 0xc02c\n"
    "\t.globl\tg_gtmenu_eu_carinfo_car_spec\ng_gtmenu_eu_carinfo_car_spec = g_gtmenu_carinfo_car_spec\n"
    "\t.globl\tg_gtmenu_carinfo_car_weight\ng_gtmenu_carinfo_car_weight = s_gtmenu_hi_bss + 0xc086\n"
    "\t.globl\tg_gtmenu_page_layout\ng_gtmenu_page_layout = s_gtmenu_hi_bss + 0xc1b8\n"
    "\t.globl\tg_gtmenu_page_doc_list\ng_gtmenu_page_doc_list = s_gtmenu_hi_bss + 0xc1bc\n"
    "\t.globl\tg_gtmenu_page_cursor_state\ng_gtmenu_page_cursor_state = s_gtmenu_hi_bss + 0xc1c0\n"
    "\t.globl\tg_gtmenu_page_cursor_y\ng_gtmenu_page_cursor_y = s_gtmenu_hi_bss + 0xc1c2\n"
    "\t.globl\tg_gtmenu_page_parse_flags\ng_gtmenu_page_parse_flags = s_gtmenu_hi_bss + 0xc1c8\n"
    "\t.globl\tg_gtmenu_page_link_color\ng_gtmenu_page_link_color = s_gtmenu_hi_bss + 0xc1dc\n"
    "\t.globl\tg_gtmenu_page_alink_color\ng_gtmenu_page_alink_color = s_gtmenu_hi_bss + 0xc1e0\n"
    "\t.globl\tg_gtmenu_page_vlink_color\ng_gtmenu_page_vlink_color = s_gtmenu_hi_bss + 0xc1e4\n"
    "\t.globl\tg_gtmenu_page_body_text_color\ng_gtmenu_page_body_text_color = s_gtmenu_hi_bss + 0xc1e8\n"
    "\t.globl\tg_gtmenu_page_cur_text_color\ng_gtmenu_page_cur_text_color = s_gtmenu_hi_bss + 0xc1ec\n"
    "\t.globl\tg_gtmenu_page_bg_color\ng_gtmenu_page_bg_color = s_gtmenu_hi_bss + 0xc1f0\n"
    "\t.globl\tg_gtmenu_page_link_rects\ng_gtmenu_page_link_rects = s_gtmenu_hi_bss + 0xc1f4\n"
    "\t.globl\tg_gtmenu_link_group_list\ng_gtmenu_link_group_list = s_gtmenu_hi_bss + 0xc1fc\n"
    "\t.globl\tg_gtmenu_link_group_tail\ng_gtmenu_link_group_tail = s_gtmenu_hi_bss + 0xc200\n"
    "\t.globl\tg_gtmenu_nav_rects_built\ng_gtmenu_nav_rects_built = s_gtmenu_hi_bss + 0xc204\n"
    "\t.globl\tg_gtmenu_page_font_width\ng_gtmenu_page_font_width = s_gtmenu_hi_bss + 0xc208\n"
    "\t.globl\tg_gtmenu_page_font_vmetrics\ng_gtmenu_page_font_vmetrics = s_gtmenu_hi_bss + 0xc20a\n"
    "\t.globl\tg_gtmenu_page_line_margins\ng_gtmenu_page_line_margins = s_gtmenu_hi_bss + 0xc210\n"
    "\t.globl\tg_gtmenu_page_pending_bg_node\ng_gtmenu_page_pending_bg_node = s_gtmenu_hi_bss + 0xc224\n"
    "\t.globl\tg_gtmenu_page_prev_drawn_node\ng_gtmenu_page_prev_drawn_node = s_gtmenu_hi_bss + 0xc228\n"
    "\t.globl\tg_gtmenu_page_last_drawn_nodes\ng_gtmenu_page_last_drawn_nodes = s_gtmenu_hi_bss + 0xc22c\n"
    "\t.globl\tg_gtmenu_hovered_link_cmd\ng_gtmenu_hovered_link_cmd = s_gtmenu_hi_bss + 0xc248\n"
    "\t.globl\tg_gtmenu_page_active_table_node\ng_gtmenu_page_active_table_node = s_gtmenu_hi_bss + 0xc258\n"
    "\t.globl\tg_gtmenu_page_cell_cursor\ng_gtmenu_page_cell_cursor = s_gtmenu_hi_bss + 0xc25c\n"
    "\t.globl\tg_gtmenu_page_table_row_counts\ng_gtmenu_page_table_row_counts = s_gtmenu_hi_bss + 0xc268\n"
    "\t.globl\tg_gtmenu_raw_arc_base\ng_gtmenu_raw_arc_base = s_gtmenu_hi_bss + 0xc2a0\n"
    "\t.globl\tg_gtmenu_eu_raw_arc_base\ng_gtmenu_eu_raw_arc_base = g_gtmenu_raw_arc_base\n"
    "\t.globl\tg_gtmenu_kanji_font_state\ng_gtmenu_kanji_font_state = s_gtmenu_hi_bss + 0xc2ac\n"
    "\t.globl\tg_gtmenu_kanji_font_rgb\ng_gtmenu_kanji_font_rgb = s_gtmenu_hi_bss + 0xc2b8\n"
    "\t.globl\tg_gtmenu_kanji_font_gpu_code\ng_gtmenu_kanji_font_gpu_code = s_gtmenu_hi_bss + 0xc2bb\n"
    "\t.globl\tg_gtmenu_ascii_font_state\ng_gtmenu_ascii_font_state = s_gtmenu_hi_bss + 0xc2cc\n"
    "\t.globl\tg_gtmenu_ascii_font_base_clut\ng_gtmenu_ascii_font_base_clut = s_gtmenu_hi_bss + 0xc2d4\n"
    "\t.globl\tg_gtmenu_ascii_font_tpage\ng_gtmenu_ascii_font_tpage = s_gtmenu_hi_bss + 0xc2d6\n"
    "\t.globl\tg_gtmenu_ascii_font_color\ng_gtmenu_ascii_font_color = s_gtmenu_hi_bss + 0xc2d8\n"
    "\t.globl\tg_gtmenu_ascii_font_gpu_code\ng_gtmenu_ascii_font_gpu_code = s_gtmenu_hi_bss + 0xc2db\n"
    "\t.globl\tg_gtmenu_ascii_font_pen_x\ng_gtmenu_ascii_font_pen_x = s_gtmenu_hi_bss + 0xc2dc\n"
    "\t.globl\tg_gtmenu_ascii_font_pen_y\ng_gtmenu_ascii_font_pen_y = s_gtmenu_hi_bss + 0xc2de\n"
    "\t.globl\tg_gtmenu_ascii_font_ot_tail\ng_gtmenu_ascii_font_ot_tail = s_gtmenu_hi_bss + 0xc2e0\n"
    "\t.globl\tg_gtmenu_ascii_font_clut\ng_gtmenu_ascii_font_clut = s_gtmenu_hi_bss + 0xc2e4\n"
    "\t.globl\tg_gtmenu_ascii_font_id\ng_gtmenu_ascii_font_id = s_gtmenu_hi_bss + 0xc2e6\n"
    "\t.globl\tg_gtmenu_ascii_font_cursor_x\ng_gtmenu_ascii_font_cursor_x = s_gtmenu_hi_bss + 0xc2e8\n"
    "\t.globl\tg_gtmenu_ascii_font_height\ng_gtmenu_ascii_font_height = s_gtmenu_hi_bss + 0xc2ea\n"
    "\t.globl\tg_gtmenu_jp_carinfo_page2_htm\ng_gtmenu_jp_carinfo_page2_htm = s_gtmenu_hi_bss + 0xc2ec\n"
    "\t.globl\tg_gtmenu_us_carinfo_page2_name\ng_gtmenu_us_carinfo_page2_name = g_gtmenu_jp_carinfo_page2_htm\n"
    "\t.globl\tg_gtmenu_default_pulse_state\ng_gtmenu_default_pulse_state = s_gtmenu_hi_bss + 0xc32c\n"
    "\t.globl\tg_gtmenu_last_html_arc_idx\ng_gtmenu_last_html_arc_idx = s_gtmenu_hi_bss + 0xc330\n"
    "\t.globl\tg_gtmenu_bg_tex_state\ng_gtmenu_bg_tex_state = s_gtmenu_hi_bss + 0xc33c\n"
    "\t.globl\tg_gtmenu_bg_tex_rect\ng_gtmenu_bg_tex_rect = s_gtmenu_hi_bss + 0xc340\n"
    "\t.globl\tg_gtmenu_bg_fade_state\ng_gtmenu_bg_fade_state = s_gtmenu_hi_bss + 0xc34c\n"
    "\t.globl\tg_gtmenu_bg_redraw_flag\ng_gtmenu_bg_redraw_flag = s_gtmenu_hi_bss + 0xc34d\n"
    "\t.globl\tg_gtmenu_eu_bg_redraw_flag\ng_gtmenu_eu_bg_redraw_flag = g_gtmenu_bg_redraw_flag\n"
    "\t.globl\tg_gtmenu_cursor_render_state\ng_gtmenu_cursor_render_state = s_gtmenu_hi_bss + 0xc35c\n"
    "\t.globl\tg_gtmenu_cursor_backup_tex\ng_gtmenu_cursor_backup_tex = s_gtmenu_hi_bss + 0xc364\n"
    "\t.globl\tg_gtmenu_cursor_backup_y\ng_gtmenu_cursor_backup_y = s_gtmenu_hi_bss + 0xc368\n"
    "\t.globl\tg_gtmenu_cursor_saved_pos\ng_gtmenu_cursor_saved_pos = s_gtmenu_hi_bss + 0xc36c\n"
    "\t.globl\tg_gtmenu_cursor_vis_flags\ng_gtmenu_cursor_vis_flags = s_gtmenu_hi_bss + 0xc374\n"
    "\t.globl\tg_gtmenu_cursor_visible\ng_gtmenu_cursor_visible = s_gtmenu_hi_bss + 0xc376\n"
    "\t.globl\tg_gtmenu_input_repeat_cfg\ng_gtmenu_input_repeat_cfg = s_gtmenu_hi_bss + 0xc378\n"
    "\t.globl\tg_gtmenu_pointer_x\ng_gtmenu_pointer_x = s_gtmenu_hi_bss + 0xc380\n"
    "\t.globl\tg_gtmenu_pointer_y\ng_gtmenu_pointer_y = s_gtmenu_hi_bss + 0xc382\n"
    "\t.globl\tg_gtmenu_pointer_min_x\ng_gtmenu_pointer_min_x = s_gtmenu_hi_bss + 0xc38c\n"
    "\t.globl\tg_gtmenu_pointer_min_y\ng_gtmenu_pointer_min_y = s_gtmenu_hi_bss + 0xc38e\n"
    "\t.globl\tg_gtmenu_pointer_max_x\ng_gtmenu_pointer_max_x = s_gtmenu_hi_bss + 0xc390\n"
    "\t.globl\tg_gtmenu_pointer_max_y\ng_gtmenu_pointer_max_y = s_gtmenu_hi_bss + 0xc392\n"
    "\t.globl\tg_gtmenu_cd_dir_sector_buf\ng_gtmenu_cd_dir_sector_buf = s_gtmenu_hi_bss + 0xc39c\n"
    "\t.globl\tg_gtmenu_cd_dir_cached_path\ng_gtmenu_cd_dir_cached_path = s_gtmenu_hi_bss + 0xcb9c\n"
    "\t.globl\tg_gtmenu_pkt_pool_size\ng_gtmenu_pkt_pool_size = s_gtmenu_hi_bss + 0xcc1c\n"
    "\t.globl\tg_gtos_gpu_pkt_ptr\ng_gtos_gpu_pkt_ptr = s_gtmenu_hi_bss + 0xcc20\n"
    "\t.globl\tg_gtmenu_pkt_ptr\ng_gtmenu_pkt_ptr = g_gtos_gpu_pkt_ptr\n"
    "\t.globl\tg_gtmenu_pkt_end\ng_gtmenu_pkt_end = s_gtmenu_hi_bss + 0xcc24\n"
    "\t.globl\tg_gtmenu_pkt_pool_bases\ng_gtmenu_pkt_pool_bases = s_gtmenu_hi_bss + 0xcc2c\n"
    "\t.globl\tg_gtmenu_pkt_pool_idx\ng_gtmenu_pkt_pool_idx = s_gtmenu_hi_bss + 0xcc34\n"
    "\t.globl\tg_gtmenu_disp_state\ng_gtmenu_disp_state = s_gtmenu_hi_bss + 0xcc3c\n"
    "\t.globl\tg_gtmenu_disp_draw0_isbg\ng_gtmenu_disp_draw0_isbg = s_gtmenu_hi_bss + 0xcc93\n"
    "\t.globl\tg_gtmenu_disp_mask_state\ng_gtmenu_disp_mask_state = s_gtmenu_hi_bss + 0xcd3c\n"
    "\t.globl\tg_gtmenu_eu_disp_vsync_mode\ng_gtmenu_eu_disp_vsync_mode = s_gtmenu_hi_bss + 0xcd40\n"
    "\t.globl\tg_gtmenu_cd_read_bytes_rem\ng_gtmenu_cd_read_bytes_rem = s_gtmenu_hi_bss + 0xcd44\n"
    "\t.globl\tg_gtmenu_cd_cur_sector_lba\ng_gtmenu_cd_cur_sector_lba = s_gtmenu_hi_bss + 0xcd48\n"
    "\t.globl\tg_gtmenu_cd_read_dst_ptr\ng_gtmenu_cd_read_dst_ptr = s_gtmenu_hi_bss + 0xcd4c\n"
    "\t.globl\tg_gtmenu_cd_last_cmd_param\ng_gtmenu_cd_last_cmd_param = s_gtmenu_hi_bss + 0xcd54\n"
    "\t.globl\tg_gtmenu_cd_last_cmd_code\ng_gtmenu_cd_last_cmd_code = s_gtmenu_hi_bss + 0xcd58\n"
    "\t.globl\tg_gtmenu_cd_last_status_word\ng_gtmenu_cd_last_status_word = s_gtmenu_hi_bss + 0xcd5c\n"
    "\t.globl\tg_gtmenu_loop_vsync_hook\ng_gtmenu_loop_vsync_hook = s_gtmenu_hi_bss + 0xcd64\n"
    "\t.globl\tg_gtmenu_loop_vblank_count\ng_gtmenu_loop_vblank_count = s_gtmenu_hi_bss + 0xcd68\n"
    "\t.globl\tg_gtmenu_loop_hooks_ptr\ng_gtmenu_loop_hooks_ptr = s_gtmenu_hi_bss + 0xcd6c\n"
    "\t.globl\tg_gtmenu_loop_frame_ticks\ng_gtmenu_loop_frame_ticks = s_gtmenu_hi_bss + 0xcd70\n"
    "\t.globl\tg_gtmenu_ot_pool\ng_gtmenu_ot_pool = s_gtmenu_hi_bss + 0xcd7c\n"
    "\t.globl\tg_gtmenu_car_file_tpage_limit\ng_gtmenu_car_file_tpage_limit = s_gtmenu_hi_bss + 0xcd90\n"
    "\t.globl\tg_gtmain_car_loader_tex_limit\ng_gtmain_car_loader_tex_limit = g_gtmenu_car_file_tpage_limit\n"
    "\t.globl\tg_gtmenu_car_file_clut_limit\ng_gtmenu_car_file_clut_limit = s_gtmenu_hi_bss + 0xcd92\n"
    "\t.globl\tg_gtmain_car_loader_pal_limit\ng_gtmain_car_loader_pal_limit = g_gtmenu_car_file_clut_limit\n"
    "\t.globl\tg_gtmenu_car_file_tpages\ng_gtmenu_car_file_tpages = s_gtmenu_hi_bss + 0xcd94\n"
    "\t.globl\tg_gtmenu_car_file_arc_hdr\ng_gtmenu_car_file_arc_hdr = s_gtmenu_hi_bss + 0xcd98\n"
    "\t.globl\tg_gtmenu_car_file_path\ng_gtmenu_car_file_path = s_gtmenu_hi_bss + 0xcd9c\n"
    "\t.globl\tg_gtmenu_car_file_arc_lba\ng_gtmenu_car_file_arc_lba = s_gtmenu_hi_bss + 0xcda0\n"
    "\t.globl\tg_gtmenu_car_file_cluts\ng_gtmenu_car_file_cluts = s_gtmenu_hi_bss + 0xcda4\n"
    "\t.globl\tg_gtmenu_cd_toc_entries\ng_gtmenu_cd_toc_entries = s_gtmenu_hi_bss + 0xcdac\n"
    "\t.globl\tg_gtmenu_mc_bios_events\ng_gtmenu_mc_bios_events = s_gtmenu_hi_bss + 0xce7c\n"
    "\t.globl\tg_gtmenu_mc_wait_idle_cb\ng_gtmenu_mc_wait_idle_cb = s_gtmenu_hi_bss + 0xce9c\n"
    "\t.globl\tg_gtmenu_pad_dma_buf\ng_gtmenu_pad_dma_buf = s_gtmenu_hi_bss + 0xceac\n"
    "\t.globl\tg_gtmenu_pad_latched_buf\ng_gtmenu_pad_latched_buf = s_gtmenu_hi_bss + 0xcf2c\n"
    "\t.globl\tg_gtmenu_pad_latched_type_byte\ng_gtmenu_pad_latched_type_byte = s_gtmenu_hi_bss + 0xcf2d\n"
    "\t.globl\tg_gtmenu_vsync_session_frames\ng_gtmenu_vsync_session_frames = s_gtmenu_hi_bss + 0xcfb0\n"
    "\t.globl\tg_gtmenu_vsync_tick_counter\ng_gtmenu_vsync_tick_counter = s_gtmenu_hi_bss + 0xcfb4\n"
    "\t.globl\tg_gtmenu_pad_poll_state\ng_gtmenu_pad_poll_state = s_gtmenu_hi_bss + 0xcfbc\n"
#endif
);
