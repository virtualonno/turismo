/* Menu shared state buffers. */
#include "gt_config.h"

#if GT_LOCALE_US
static unsigned char s_gtmenu_bss_hi_us_origin[0x8];
static unsigned char g_gtmenu_gtos_player_state[0x3d];
static unsigned char g_gtmenu_lang_unit_mode;
static unsigned char s_ext_45_1[0x2];
static unsigned char g_gtmenu_save_payload[0x4];
static unsigned char g_gtmenu_player_credits[0x4];
static unsigned char g_gtmenu_game_day[0x10];
static unsigned char g_gtmenu_selected_garage_idx[0x2];
static unsigned char g_gtmenu_garage_car_count[0x2];
static unsigned char g_gtmenu_garage_car_prices[0x4];
static unsigned char s_ext_64_1[0x18c];
static unsigned char g_gtmenu_garage_cars[0x4];
static unsigned char s_ext_1f4_1[0x257c];
static unsigned char g_gtmenu_owned_parts_bitfield[0x4];
static unsigned char s_ext_2774_1[0x424];
static unsigned char g_gtmenu_intl_license_times[0x4];
static unsigned char s_ext_2b9c_1[0x1514];
static unsigned char g_gtmenu_cup_results[0x4];
static unsigned char s_ext_40b4_1[0x2aa8];
static unsigned char g_gtmenu_player_records_tail[0xf];
static unsigned char option_bgm_volume;
static unsigned char option_se_volume[0x80];
static unsigned char g_gtmenu_unlock_flags[0x4];
static unsigned char g_gtmenu_return_entry_mode[0x4];
static unsigned char s_ext_6bf4_1[0x4];
static unsigned char g_gtmenu_launch_game_mode[0x4];
static unsigned char s_ext_6bfc_1[0x47e8];
static unsigned char g_gtmenu_eu_loc_str_buf[0x1d];
static unsigned char g_gtmenu_loc_part_brake_ctrl;
static unsigned char s_ext_b405_1[0x2];
static unsigned char s_ext_b405_2[0x15];
static unsigned char g_gtmenu_loc_part_displacement_up;
static unsigned char s_ext_b41d_1[0x2];
static unsigned char s_ext_b41d_2[0x1f];
static unsigned char g_gtmenu_loc_part_port_polish;
static unsigned char s_ext_b43f_1[0x1c];
static unsigned char g_gtmenu_us_loc_mc_checking_str[0x4];
static unsigned char s_ext_b45c_1[0x18];
static unsigned char g_gtmenu_us_loc_day_fmt[0x2e];
static unsigned char g_gtmenu_loc_champ_info_heading[0x2];
static unsigned char s_ext_b4a6_1[0x6b];
static unsigned char g_gtmenu_loc_part_brakes;
static unsigned char s_ext_b513_1[0x4];
static unsigned char s_ext_b513_2[0x3];
static unsigned char g_gtmenu_loc_part_na_tune;
static unsigned char s_ext_b51b_1[0x4];
static unsigned char s_ext_b51b_2[0xa];
static unsigned char g_gtmenu_loc_part_clutch[0x2];
static unsigned char s_ext_b52a_1[0x4];
static unsigned char s_ext_b52a_2[0x20];
static unsigned char g_gtmenu_loc_part_turbo[0xf];
static unsigned char g_gtmenu_loc_part_suspension;
static unsigned char s_ext_b55f_1[0x37];
static unsigned char g_gtmenu_loc_part_tires;
static unsigned char s_ext_b597_1[0xa];
static unsigned char g_gtmenu_loc_spec_labels[0x2];
static unsigned char s_ext_b5a2_1[0x4];
static unsigned char s_ext_b5a2_2[0xf7];
static unsigned char g_gtmenu_loc_price_label;
static unsigned char s_ext_b69f_1[0x7];
static unsigned char g_gtmenu_loc_drivetrain_label;
static unsigned char s_ext_b6a7_1[0xa];
static unsigned char g_gtmenu_loc_mc_slot1_label[0x2];
static unsigned char s_ext_b6b2_1[0x4];
static unsigned char s_ext_b6b2_2[0xf];
static unsigned char g_gtmenu_loc_mc_slot2_label;
static unsigned char s_ext_b6c7_1[0x14];
static unsigned char g_gtmenu_loc_mc_status_ok[0x4];
static unsigned char s_ext_b6dc_1[0x12];
static unsigned char g_gtmenu_loc_mc_status_err[0x2];
static unsigned char s_ext_b6f2_1[0x4];
static unsigned char s_ext_b6f2_2[0x11];
static unsigned char g_gtmenu_loc_mc_select_gear;
static unsigned char s_ext_b709_1[0x2];
static unsigned char s_ext_b709_2[0x4];
static unsigned char s_ext_b709_3[0xe];
static unsigned char g_gtmenu_loc_mc_select_done[0x2];
static unsigned char s_ext_b71e_1[0x14];
static unsigned char g_gtmenu_loc_mc_please_wait[0x4];
static unsigned char s_ext_b734_1[0xf];
static unsigned char g_gtmenu_loc_mc_to_course_sel;
static unsigned char s_ext_b747_1[0x1b];
static unsigned char g_gtmenu_loc_mc_checking;
static unsigned char s_ext_b763_1[0x4];
static unsigned char s_ext_b763_2[0x19];
static unsigned char g_gtmenu_loc_mc_not_inserted;
static unsigned char s_ext_b781_1[0x2];
static unsigned char s_ext_b781_2[0x4];
static unsigned char s_ext_b781_3[0x1c];
static unsigned char g_gtmenu_loc_mc_comm_failed[0x4];
static unsigned char s_ext_b7a4_1[0x21];
static unsigned char g_gtmenu_loc_mc_unformatted;
static unsigned char s_ext_b7c9_1[0x2];
static unsigned char s_ext_b7c9_2[0x4];
static unsigned char s_ext_b7c9_3[0x1b];
static unsigned char g_gtmenu_loc_mc_loading_data;
static unsigned char s_ext_b7eb_1[0x4];
static unsigned char s_ext_b7eb_2[0x1a];
static unsigned char g_gtmenu_loc_mc_no_game_data[0x2];
static unsigned char s_ext_b80a_1[0x4];
static unsigned char s_ext_b80a_2[0x16];
static unsigned char g_gtmenu_loc_mc_load_failed[0x2];
static unsigned char s_ext_b826_1[0x27];
static unsigned char g_gtmenu_loc_mc_data_corrupt;
static unsigned char s_ext_b84f_1[0x1b];
static unsigned char g_gtmenu_loc_mc_swap_retry_prompt;
static unsigned char s_ext_b86b_1[0x4];
static unsigned char s_ext_b86b_2[0x21];
static unsigned char g_gtmenu_loc_mc_no_garage_cars;
static unsigned char s_ext_b891_1[0x2];
static unsigned char s_ext_b891_2[0x4];
static unsigned char s_ext_b891_3[0x37];
static unsigned char g_gtmenu_loc_trans_at_mt_labels;
static unsigned char s_ext_b8cf_1[0x15];
static unsigned char g_gtmenu_us_loc_nothing_label;
static unsigned char s_ext_b8e5_1[0x2];
static unsigned char s_ext_b8e5_2[0x1be];
static unsigned char g_gtmenu_loc_part_driveshaft[0x2];
static unsigned char s_ext_baa6_1[0x1a];
static unsigned char g_gtmenu_loc_part_muffler[0x2];
static unsigned char s_ext_bac2_1[0x4];
static unsigned char s_ext_bac2_2[0x32];
static unsigned char g_gtmenu_loc_part_intercooler[0x2];
static unsigned char s_ext_bafa_1[0x4];
static unsigned char s_ext_bafa_2[0x45];
static unsigned char g_gtmenu_loc_part_computer;
static unsigned char s_ext_bb45_1[0x2];
static unsigned char s_ext_bb45_2[0xf];
static unsigned char g_gtmenu_loc_part_front_stab;
static unsigned char s_ext_bb57_1[0x13];
static unsigned char g_gtmenu_loc_part_rear_stab;
static unsigned char s_ext_bb6b_1[0x4];
static unsigned char s_ext_bb6b_2[0xc6];
static unsigned char g_gtmenu_loc_part_transmission[0x2];
static unsigned char s_ext_bc36_1[0xee];
static unsigned char g_gtmenu_loc_already_owned_label[0x2];
static unsigned char s_ext_bd26_1[0x16];
static unsigned char g_gtmenu_loc_power_unit_label[0x2];
static unsigned char s_ext_bd3e_1[0x4];
static unsigned char g_gtmenu_cursor_target_y[0x4];
static unsigned char g_gtmenu_cursor_cur_x[0x4];
static unsigned char g_gtmenu_nav_rect_count[0x4];
static unsigned char g_gtmenu_cursor_cur_y[0x4];
static unsigned char g_gtmenu_cursor_focused_idx[0x4];
static unsigned char g_gtmenu_nav_rects[0x4];
static unsigned char g_gtmenu_cursor_target_x[0x4];
static unsigned char s_ext_bd5c_1[0x8];
static unsigned char g_gtmenu_browser_config[0x4];
static unsigned char g_gtmenu_gfx_pool_config[0x4];
static unsigned char s_ext_bd6c_1[0x8];
static unsigned char g_gtmenu_page_screen_cfg[0x4];
static unsigned char g_gtmenu_input_viewport_dims[0x4];
static unsigned char g_gtmenu_page_default_bounds[0x8];
static unsigned char g_gtmenu_page_body_font_cfg[0x8];
static unsigned char g_gtmenu_page_h1_font_size[0x4];
static unsigned char g_gtmenu_page_h2_font_size[0x4];
static unsigned char g_gtmenu_page_h3_font_size[0x4];
static unsigned char g_gtmenu_page_h4_font_size[0x4];
static unsigned char g_gtmenu_page_h5_font_size[0x4];
static unsigned char g_gtmenu_page_hr_default_height[0x2];
static unsigned char g_gtmenu_page_table_defaults[0x2];
static unsigned char s_ext_bda6_1[0x28];
static unsigned char g_gtmenu_bg_img_vram_pos[0x8];
static unsigned char g_gtmenu_inline_img_vram_alloc[0xc];
static unsigned char g_gtmenu_glyph_cache_vram_cfg[0x4];
static unsigned char s_ext_bde4_1[0x8c];
static unsigned char g_gtmenu_gamemode_page_name[0x4];
static unsigned char s_ext_be74_1[0x74];
static unsigned char g_gtmenu_nameentry_page_name[0x4];
static unsigned char s_ext_beec_1[0x98];
static unsigned char g_gtmenu_cursor_clip_rects[0x10];
static unsigned char g_gtmenu_cursor_settle_frames[0x2];
static unsigned char g_gtmenu_title_idle_frames[0x2];
static unsigned char g_gtmenu_active_event_handler[0x4];
static unsigned char s_ext_bf9c_1[0x8];
static unsigned char g_gtmenu_prev_page_id[0x2];
static unsigned char g_gtmenu_cur_maker_id[0x2];
static unsigned char g_gtmenu_cur_page_id[0x2];
static unsigned char g_gtmenu_cur_page_sub_id[0x2];
static unsigned char s_ext_bfae_1[0x8];
static unsigned char g_gtmenu_carinfo_perf_stats[0x70];
static unsigned char g_gtmenu_carinfo_car_spec[0x5a];
static unsigned char g_gtmenu_carinfo_car_weight[0x2];
static unsigned char s_ext_c082_1[0x4];
static unsigned char s_ext_c082_2[0x12c];
static unsigned char g_gtmenu_page_layout[0x4];
static unsigned char g_gtmenu_page_doc_list[0x4];
static unsigned char g_gtmenu_page_cursor_state[0x2];
static unsigned char g_gtmenu_page_cursor_y[0x2];
static unsigned char s_ext_c1be_1[0x4];
static unsigned char g_gtmenu_page_parse_flags[0x4];
static unsigned char s_ext_c1c4_1[0x10];
static unsigned char g_gtmenu_page_link_color[0x4];
static unsigned char g_gtmenu_page_alink_color[0x4];
static unsigned char g_gtmenu_page_vlink_color[0x4];
static unsigned char g_gtmenu_page_body_text_color[0x4];
static unsigned char g_gtmenu_page_cur_text_color[0x4];
static unsigned char g_gtmenu_page_bg_color[0x4];
static unsigned char g_gtmenu_page_link_rects[0x8];
static unsigned char g_gtmenu_link_group_list[0x4];
static unsigned char g_gtmenu_link_group_tail[0x4];
static unsigned char g_gtmenu_nav_rects_built[0x4];
static unsigned char g_gtmenu_page_font_width[0x2];
static unsigned char g_gtmenu_page_font_vmetrics[0x2];
static unsigned char s_ext_c206_1[0x4];
static unsigned char g_gtmenu_page_line_margins[0x4];
static unsigned char s_ext_c20c_1[0x10];
static unsigned char g_gtmenu_page_pending_bg_node[0x4];
static unsigned char g_gtmenu_page_prev_drawn_node[0x4];
static unsigned char g_gtmenu_page_last_drawn_nodes[0x1c];
static unsigned char g_gtmenu_hovered_link_cmd[0x4];
static unsigned char s_ext_c244_1[0xc];
static unsigned char g_gtmenu_page_active_table_node[0x4];
static unsigned char g_gtmenu_page_cell_cursor[0xc];
static unsigned char g_gtmenu_page_table_row_counts[0x4];
static unsigned char s_ext_c264_1[0x34];
static unsigned char g_gtmenu_raw_arc_base[0x4];
static unsigned char s_ext_c29c_1[0x8];
static unsigned char g_gtmenu_kanji_font_state[0xc];
static unsigned char g_gtmenu_kanji_font_rgb[0x2];
static unsigned char s_ext_c2b4_1;
static unsigned char g_gtmenu_kanji_font_gpu_code;
static unsigned char s_ext_c2b7_1[0x10];
static unsigned char g_gtmenu_ascii_font_state[0x8];
static unsigned char g_gtmenu_ascii_font_base_clut[0x2];
static unsigned char g_gtmenu_ascii_font_tpage[0x2];
static unsigned char g_gtmenu_ascii_font_color[0x2];
static unsigned char s_ext_c2d4_1;
static unsigned char g_gtmenu_ascii_font_gpu_code;
static unsigned char g_gtmenu_ascii_font_pen_x[0x2];
static unsigned char g_gtmenu_ascii_font_pen_y[0x2];
static unsigned char g_gtmenu_ascii_font_ot_tail[0x4];
static unsigned char g_gtmenu_ascii_font_clut[0x2];
static unsigned char g_gtmenu_ascii_font_id[0x2];
static unsigned char g_gtmenu_ascii_font_cursor_x[0x2];
static unsigned char g_gtmenu_ascii_font_height[0x2];
static unsigned char g_gtmenu_jp_carinfo_page2_htm[0x40];
static unsigned char g_gtmenu_default_pulse_state[0x4];
static unsigned char g_gtmenu_last_html_arc_idx[0x4];
static unsigned char s_ext_c32c_1[0x8];
static unsigned char g_gtmenu_bg_tex_state[0x4];
static unsigned char g_gtmenu_bg_tex_rect[0x4];
static unsigned char s_ext_c33c_1[0x8];
static unsigned char g_gtmenu_bg_fade_state;
static unsigned char g_gtmenu_bg_redraw_flag;
static unsigned char s_ext_c349_1[0x2];
static unsigned char s_ext_c349_2[0x4];
static unsigned char s_ext_c349_3[0x8];
static unsigned char g_gtmenu_cursor_render_state[0x8];
static unsigned char g_gtmenu_cursor_backup_tex[0x4];
static unsigned char g_gtmenu_cursor_backup_y[0x4];
static unsigned char g_gtmenu_cursor_saved_pos[0x8];
static unsigned char g_gtmenu_cursor_vis_flags[0x2];
static unsigned char g_gtmenu_cursor_visible[0x2];
static unsigned char g_gtmenu_input_repeat_cfg[0x4];
static unsigned char s_ext_c374_1[0x4];
static unsigned char g_gtmenu_pointer_x[0x2];
static unsigned char g_gtmenu_pointer_y[0x2];
static unsigned char s_ext_c37e_1[0x8];
static unsigned char g_gtmenu_pointer_min_x[0x2];
static unsigned char g_gtmenu_pointer_min_y[0x2];
static unsigned char g_gtmenu_pointer_max_x[0x2];
static unsigned char g_gtmenu_pointer_max_y[0x2];
static unsigned char s_ext_c38e_1[0x8];
static unsigned char g_gtmenu_cd_dir_sector_buf[0x800];
static unsigned char g_gtmenu_cd_dir_cached_path[0x80];
static unsigned char g_gpu_pkt_pool_size[0x4];
static unsigned char g_gpu_pkt_ptr[0x4];
static unsigned char g_gtmenu_pkt_end[0x8];
static unsigned char g_gpu_pkt_bases[0x8];
static unsigned char g_gtmenu_pkt_pool_idx[0x8];
static unsigned char g_disp_state[0x57];
static unsigned char g_gtmenu_disp_draw0_isbg;
static unsigned char s_ext_cc8f_1[0xa8];
static unsigned char g_gtmenu_disp_mask_state[0x4];
static unsigned char g_gtmenu_disp_vsync_mode[0x4];
static unsigned char g_gtmenu_cd_read_bytes_rem[0x4];
static unsigned char g_gtmenu_cd_cur_sector_lba[0x4];
static unsigned char g_gtmenu_cd_read_dst_ptr[0x8];
static unsigned char g_gtmenu_cd_last_cmd_param[0x4];
static unsigned char g_gtmenu_cd_last_cmd_code[0x4];
static unsigned char g_gtmenu_cd_last_status_word[0x8];
static unsigned char g_gtmenu_loop_vsync_hook[0x4];
static unsigned char g_gtmenu_loop_vblank_count[0x4];
static unsigned char g_gtmenu_loop_hooks_ptr[0x4];
static unsigned char g_gtmenu_loop_frame_ticks[0x4];
static unsigned char s_ext_cd6c_1[0x8];
static unsigned char g_gtmenu_ot_pool[0x14];
static unsigned char g_gtmain_car_loader_tex_limit[0x2];
static unsigned char g_gtmenu_car_file_clut_limit[0x2];
static unsigned char g_gtmenu_car_file_tpages[0x4];
static unsigned char g_gtmenu_car_file_arc_hdr[0x4];
static unsigned char g_gtmenu_car_file_path[0x4];
static unsigned char g_gtmenu_car_file_arc_lba[0x4];
static unsigned char g_gtmenu_car_file_cluts[0x8];
static unsigned char g_gtmenu_cd_toc_entries[0xd0];
static unsigned char g_gtmenu_mc_bios_events[0x20];
static unsigned char g_gtmenu_mc_wait_idle_cb[0x10];
static unsigned char g_gtmenu_pad_dma_buf[0x80];
static unsigned char g_gtmenu_pad_latched_buf;
static unsigned char g_gtmenu_pad_latched_type_byte;
static unsigned char s_ext_cf29_1[0x2];
static unsigned char s_ext_cf29_2[0x4];
static unsigned char s_ext_cf29_3[0x7c];
static unsigned char g_gtmenu_vsync_session_frames[0x4];
static unsigned char g_gtmenu_vsync_tick_counter[0x8];
static unsigned char g_gtmenu_pad_poll_state[0x60];

asm(
    "\t.globl\tg_gtmenu_gtos_player_state\n"
    "\t.globl\tg_gtmenu_intl_gtos_player_state\ng_gtmenu_intl_gtos_player_state = g_gtmenu_gtos_player_state\n"
    "\t.globl\tg_gtmenu_lang_unit_mode\n"
    "\t.globl\tg_gtmenu_save_payload\n"
    "\t.globl\tg_gtmenu_us_save_payload\ng_gtmenu_us_save_payload = g_gtmenu_save_payload\n"
    "\t.globl\tg_gtmenu_player_credits\n"
    "\t.globl\tg_gtmenu_game_day\n"
    "\t.globl\tg_gtmenu_selected_garage_idx\n"
    "\t.globl\tg_gtmenu_garage_car_count\n"
    "\t.globl\tg_gtmenu_garage_car_prices\n"
    "\t.globl\tg_gtmenu_garage_cars\n"
    "\t.globl\tg_gtmenu_owned_parts_bitfield\n"
    "\t.globl\tg_gtmenu_intl_license_times\n"
    "\t.globl\tg_gtmenu_cup_results\n"
    "\t.globl\tg_gtmenu_player_records_tail\n"
    "\t.globl\toption_bgm_volume\n"
    "\t.globl\toption_se_volume\n"
    "\t.globl\tg_gtmenu_unlock_flags\n"
    "\t.globl\tg_gtmenu_return_entry_mode\n"
    "\t.globl\tg_gtmenu_launch_game_mode\n"
    "\t.globl\tg_gtmenu_eu_loc_str_buf\n"
    "\t.globl\tg_gtmenu_us_loc_str_buf\ng_gtmenu_us_loc_str_buf = g_gtmenu_eu_loc_str_buf\n"
    "\t.globl\tg_gtmenu_loc_part_brake_ctrl\n"
    "\t.globl\tg_gtmenu_loc_part_displacement_up\n"
    "\t.globl\tg_gtmenu_loc_part_port_polish\n"
    "\t.globl\tg_gtmenu_us_loc_mc_checking_str\n"
    "\t.globl\tg_gtmenu_us_loc_day_fmt\n"
    "\t.globl\tg_gtmenu_loc_champ_info_heading\n"
    "\t.globl\tg_gtmenu_loc_part_brakes\n"
    "\t.globl\tg_gtmenu_loc_part_na_tune\n"
    "\t.globl\tg_gtmenu_loc_part_clutch\n"
    "\t.globl\tg_gtmenu_loc_part_turbo\n"
    "\t.globl\tg_gtmenu_loc_part_suspension\n"
    "\t.globl\tg_gtmenu_loc_part_tires\n"
    "\t.globl\tg_gtmenu_loc_spec_labels\n"
    "\t.globl\tg_gtmenu_loc_price_label\n"
    "\t.globl\tg_gtmenu_loc_drivetrain_label\n"
    "\t.globl\tg_gtmenu_loc_mc_slot1_label\n"
    "\t.globl\tg_gtmenu_loc_mc_slot2_label\n"
    "\t.globl\tg_gtmenu_loc_mc_status_ok\n"
    "\t.globl\tg_gtmenu_loc_mc_status_err\n"
    "\t.globl\tg_gtmenu_loc_mc_select_gear\n"
    "\t.globl\tg_gtmenu_loc_mc_select_done\n"
    "\t.globl\tg_gtmenu_loc_mc_please_wait\n"
    "\t.globl\tg_gtmenu_loc_mc_to_course_sel\n"
    "\t.globl\tg_gtmenu_loc_mc_checking\n"
    "\t.globl\tg_gtmenu_loc_mc_not_inserted\n"
    "\t.globl\tg_gtmenu_loc_mc_comm_failed\n"
    "\t.globl\tg_gtmenu_loc_mc_unformatted\n"
    "\t.globl\tg_gtmenu_loc_mc_loading_data\n"
    "\t.globl\tg_gtmenu_loc_mc_no_game_data\n"
    "\t.globl\tg_gtmenu_loc_mc_load_failed\n"
    "\t.globl\tg_gtmenu_loc_mc_data_corrupt\n"
    "\t.globl\tg_gtmenu_loc_mc_swap_retry_prompt\n"
    "\t.globl\tg_gtmenu_loc_mc_no_garage_cars\n"
    "\t.globl\tg_gtmenu_loc_trans_at_mt_labels\n"
    "\t.globl\tg_gtmenu_us_loc_nothing_label\n"
    "\t.globl\tg_gtmenu_loc_part_driveshaft\n"
    "\t.globl\tg_gtmenu_loc_part_muffler\n"
    "\t.globl\tg_gtmenu_loc_part_intercooler\n"
    "\t.globl\tg_gtmenu_loc_part_computer\n"
    "\t.globl\tg_gtmenu_loc_part_front_stab\n"
    "\t.globl\tg_gtmenu_loc_part_rear_stab\n"
    "\t.globl\tg_gtmenu_loc_part_transmission\n"
    "\t.globl\tg_gtmenu_loc_already_owned_label\n"
    "\t.globl\tg_gtmenu_loc_power_unit_label\n"
    "\t.globl\tg_gtmenu_cursor_target_y\n"
    "\t.globl\tg_gtmenu_cursor_cur_x\n"
    "\t.globl\tg_gtmenu_nav_rect_count\n"
    "\t.globl\tg_gtmenu_cursor_cur_y\n"
    "\t.globl\tg_gtmenu_cursor_focused_idx\n"
    "\t.globl\tg_gtmenu_nav_rects\n"
    "\t.globl\tg_gtmenu_cursor_target_x\n"
    "\t.globl\tg_gtmenu_browser_config\n"
    "\t.globl\tg_gtmenu_gfx_pool_config\n"
    "\t.globl\tg_gtmenu_page_screen_cfg\n"
    "\t.globl\tg_gtmenu_input_viewport_dims\n"
    "\t.globl\tg_gtmenu_page_default_bounds\n"
    "\t.globl\tg_gtmenu_page_body_font_cfg\n"
    "\t.globl\tg_gtmenu_page_h1_font_size\n"
    "\t.globl\tg_gtmenu_page_h2_font_size\n"
    "\t.globl\tg_gtmenu_page_h3_font_size\n"
    "\t.globl\tg_gtmenu_page_h4_font_size\n"
    "\t.globl\tg_gtmenu_page_h5_font_size\n"
    "\t.globl\tg_gtmenu_page_hr_default_height\n"
    "\t.globl\tg_gtmenu_page_table_defaults\n"
    "\t.globl\tg_gtmenu_bg_img_vram_pos\n"
    "\t.globl\tg_gtmenu_inline_img_vram_alloc\n"
    "\t.globl\tg_gtmenu_glyph_cache_vram_cfg\n"
    "\t.globl\tg_gtmenu_gamemode_page_name\n"
    "\t.globl\tg_gtmenu_nameentry_page_name\n"
    "\t.globl\tg_gtmenu_cursor_clip_rects\n"
    "\t.globl\tg_gtmenu_cursor_settle_frames\n"
    "\t.globl\tg_gtmenu_title_idle_frames\n"
    "\t.globl\tg_gtmenu_active_event_handler\n"
    "\t.globl\tg_gtmenu_prev_page_id\n"
    "\t.globl\tg_gtmenu_cur_maker_id\n"
    "\t.globl\tg_gtmenu_cur_page_id\n"
    "\t.globl\tg_gtmenu_eu_active_event_handler\ng_gtmenu_eu_active_event_handler = g_gtmenu_cur_page_id\n"
    "\t.globl\tg_gtmenu_cur_page_sub_id\n"
    "\t.globl\tg_gtmenu_carinfo_perf_stats\n"
    "\t.globl\tg_gtmenu_carinfo_car_spec\n"
    "\t.globl\tg_gtmenu_carinfo_car_weight\n"
    "\t.globl\tg_gtmenu_page_layout\n"
    "\t.globl\tg_gtmenu_page_doc_list\n"
    "\t.globl\tg_gtmenu_page_cursor_state\n"
    "\t.globl\tg_gtmenu_page_cursor_y\n"
    "\t.globl\tg_gtmenu_page_parse_flags\n"
    "\t.globl\tg_gtmenu_page_link_color\n"
    "\t.globl\tg_gtmenu_page_alink_color\n"
    "\t.globl\tg_gtmenu_page_vlink_color\n"
    "\t.globl\tg_gtmenu_page_body_text_color\n"
    "\t.globl\tg_gtmenu_page_cur_text_color\n"
    "\t.globl\tg_gtmenu_page_bg_color\n"
    "\t.globl\tg_gtmenu_page_link_rects\n"
    "\t.globl\tg_gtmenu_link_group_list\n"
    "\t.globl\tg_gtmenu_link_group_tail\n"
    "\t.globl\tg_gtmenu_nav_rects_built\n"
    "\t.globl\tg_gtmenu_page_font_width\n"
    "\t.globl\tg_gtmenu_page_font_vmetrics\n"
    "\t.globl\tg_gtmenu_page_line_margins\n"
    "\t.globl\tg_gtmenu_page_pending_bg_node\n"
    "\t.globl\tg_gtmenu_page_prev_drawn_node\n"
    "\t.globl\tg_gtmenu_page_last_drawn_nodes\n"
    "\t.globl\tg_gtmenu_hovered_link_cmd\n"
    "\t.globl\tg_gtmenu_page_active_table_node\n"
    "\t.globl\tg_gtmenu_page_cell_cursor\n"
    "\t.globl\tg_gtmenu_page_table_row_counts\n"
    "\t.globl\tg_gtmenu_raw_arc_base\n"
    "\t.globl\tg_gtmenu_us_raw_arc_base\ng_gtmenu_us_raw_arc_base = g_gtmenu_raw_arc_base\n"
    "\t.globl\tg_gtmenu_kanji_font_state\n"
    "\t.globl\tg_gtmenu_kanji_font_rgb\n"
    "\t.globl\tg_gtmenu_kanji_font_gpu_code\n"
    "\t.globl\tg_gtmenu_ascii_font_state\n"
    "\t.globl\tg_gtmenu_ascii_font_base_clut\n"
    "\t.globl\tg_gtmenu_ascii_font_tpage\n"
    "\t.globl\tg_gtmenu_ascii_font_color\n"
    "\t.globl\tg_gtmenu_ascii_font_gpu_code\n"
    "\t.globl\tg_gtmenu_ascii_font_pen_x\n"
    "\t.globl\tg_gtmenu_ascii_font_pen_y\n"
    "\t.globl\tg_gtmenu_ascii_font_ot_tail\n"
    "\t.globl\tg_gtmenu_ascii_font_clut\n"
    "\t.globl\tg_gtmenu_ascii_font_id\n"
    "\t.globl\tg_gtmenu_ascii_font_cursor_x\n"
    "\t.globl\tg_gtmenu_ascii_font_height\n"
    "\t.globl\tg_gtmenu_jp_carinfo_page2_htm\n"
    "\t.globl\tg_gtmenu_us_carinfo_page2_name\ng_gtmenu_us_carinfo_page2_name = g_gtmenu_jp_carinfo_page2_htm\n"
    "\t.globl\tg_gtmenu_default_pulse_state\n"
    "\t.globl\tg_gtmenu_last_html_arc_idx\n"
    "\t.globl\tg_gtmenu_bg_tex_state\n"
    "\t.globl\tg_gtmenu_bg_tex_rect\n"
    "\t.globl\tg_gtmenu_bg_fade_state\n"
    "\t.globl\tg_gtmenu_bg_redraw_flag\n"
    "\t.globl\tg_gtmenu_cursor_render_state\n"
    "\t.globl\tg_gtmenu_cursor_backup_tex\n"
    "\t.globl\tg_gtmenu_cursor_backup_y\n"
    "\t.globl\tg_gtmenu_cursor_saved_pos\n"
    "\t.globl\tg_gtmenu_cursor_vis_flags\n"
    "\t.globl\tg_gtmenu_cursor_visible\n"
    "\t.globl\tg_gtmenu_input_repeat_cfg\n"
    "\t.globl\tg_gtmenu_pointer_x\n"
    "\t.globl\tg_gtmenu_pointer_y\n"
    "\t.globl\tg_gtmenu_pointer_min_x\n"
    "\t.globl\tg_gtmenu_pointer_min_y\n"
    "\t.globl\tg_gtmenu_pointer_max_x\n"
    "\t.globl\tg_gtmenu_pointer_max_y\n"
    "\t.globl\tg_gtmenu_cd_dir_sector_buf\n"
    "\t.globl\tg_gtmenu_cd_dir_cached_path\n"
    "\t.globl\tg_gpu_pkt_pool_size\n"
    "\t.globl\tg_gpu_pkt_ptr\n"
    "\t.globl\tg_gtmenu_pkt_end\n"
    "\t.globl\tg_gpu_pkt_bases\n"
    "\t.globl\tg_gtmenu_pkt_pool_idx\n"
    "\t.globl\tg_disp_state\n"
    "\t.globl\tg_gtmenu_disp_draw0_isbg\n"
    "\t.globl\tg_gtmenu_disp_mask_state\n"
    "\t.globl\tg_gtmenu_disp_vsync_mode\n"
    "\t.globl\tg_gtmenu_cd_read_bytes_rem\n"
    "\t.globl\tg_gtmenu_cd_cur_sector_lba\n"
    "\t.globl\tg_gtmenu_cd_read_dst_ptr\n"
    "\t.globl\tg_gtmenu_cd_last_cmd_param\n"
    "\t.globl\tg_gtmenu_cd_last_cmd_code\n"
    "\t.globl\tg_gtmenu_cd_last_status_word\n"
    "\t.globl\tg_gtmenu_loop_vsync_hook\n"
    "\t.globl\tg_gtmenu_loop_vblank_count\n"
    "\t.globl\tg_gtmenu_loop_hooks_ptr\n"
    "\t.globl\tg_gtmenu_loop_frame_ticks\n"
    "\t.globl\tg_gtmenu_ot_pool\n"
    "\t.globl\tg_gtmain_car_loader_tex_limit\n"
    "\t.globl\tg_gtmenu_car_file_tpage_limit\ng_gtmenu_car_file_tpage_limit = g_gtmain_car_loader_tex_limit\n"
    "\t.globl\tg_gtmenu_car_file_clut_limit\n"
    "\t.globl\tg_gtmain_car_loader_pal_limit\ng_gtmain_car_loader_pal_limit = g_gtmenu_car_file_clut_limit\n"
    "\t.globl\tg_gtmenu_car_file_tpages\n"
    "\t.globl\tg_gtmenu_car_file_arc_hdr\n"
    "\t.globl\tg_gtmenu_car_file_path\n"
    "\t.globl\tg_gtmenu_car_file_arc_lba\n"
    "\t.globl\tg_gtmenu_car_file_cluts\n"
    "\t.globl\tg_gtmenu_cd_toc_entries\n"
    "\t.globl\tg_gtmenu_mc_bios_events\n"
    "\t.globl\tg_gtmenu_mc_wait_idle_cb\n"
    "\t.globl\tg_gtmenu_pad_dma_buf\n"
    "\t.globl\tg_gtmenu_pad_latched_buf\n"
    "\t.globl\tg_gtmenu_pad_latched_type_byte\n"
    "\t.globl\tg_gtmenu_vsync_session_frames\n"
    "\t.globl\tg_gtmenu_vsync_tick_counter\n"
    "\t.globl\tg_gtmenu_pad_poll_state\n"
);
#else
static unsigned char s_gtmenu_bss_hi_eu_origin[0x8];
static unsigned char g_gtmenu_gtos_player_state[0x3d];
static unsigned char g_gtmenu_lang_unit_mode;
static unsigned char s_ext_45_1[0x2];
static unsigned char g_gtmenu_save_payload[0x4];
static unsigned char g_gtmenu_player_credits[0x4];
static unsigned char g_gtmenu_game_day[0x10];
static unsigned char g_gtmenu_selected_garage_idx[0x2];
static unsigned char g_gtmenu_garage_car_count[0x2];
static unsigned char g_gtmenu_garage_car_prices[0x4];
static unsigned char s_ext_64_1[0x18c];
static unsigned char g_gtmenu_garage_cars[0x4];
static unsigned char s_ext_1f4_1[0x257c];
static unsigned char g_gtmenu_owned_parts_bitfield[0x4];
static unsigned char s_ext_2774_1[0x424];
static unsigned char g_gtmenu_intl_license_times[0x4];
static unsigned char s_ext_2b9c_1[0x1514];
static unsigned char g_gtmenu_cup_results[0x4];
static unsigned char s_ext_40b4_1[0x2aa8];
static unsigned char g_gtmenu_player_records_tail[0xf];
static unsigned char option_bgm_volume;
static unsigned char option_se_volume[0x80];
static unsigned char g_gtmenu_unlock_flags[0x4];
static unsigned char g_gtmenu_return_entry_mode[0x4];
static unsigned char s_ext_6bf4_1[0x4];
static unsigned char g_gtmenu_launch_game_mode[0x4];
static unsigned char s_ext_6bfc_1[0x47e8];
static unsigned char g_gtmenu_eu_loc_str_buf[0x1d];
static unsigned char g_gtmenu_loc_part_brake_ctrl;
static unsigned char s_ext_b405_1[0x2];
static unsigned char s_ext_b405_2[0x15];
static unsigned char g_gtmenu_loc_part_displacement_up;
static unsigned char s_ext_b41d_1[0x2];
static unsigned char s_ext_b41d_2[0x1f];
static unsigned char g_gtmenu_loc_part_port_polish;
static unsigned char s_ext_b43f_1[0x1c];
static unsigned char g_gtmenu_eu_loc_mc_checking_str[0x4];
static unsigned char s_ext_b45c_1[0x18];
static unsigned char g_gtmenu_eu_loc_day_fmt[0x2e];
static unsigned char g_gtmenu_loc_champ_info_heading[0x2];
static unsigned char s_ext_b4a6_1[0x6b];
static unsigned char g_gtmenu_loc_part_brakes;
static unsigned char s_ext_b513_1[0x4];
static unsigned char s_ext_b513_2[0x3];
static unsigned char g_gtmenu_loc_part_na_tune;
static unsigned char s_ext_b51b_1[0x4];
static unsigned char s_ext_b51b_2[0xa];
static unsigned char g_gtmenu_loc_part_clutch[0x2];
static unsigned char s_ext_b52a_1[0x4];
static unsigned char s_ext_b52a_2[0x20];
static unsigned char g_gtmenu_loc_part_turbo[0xf];
static unsigned char g_gtmenu_loc_part_suspension;
static unsigned char s_ext_b55f_1[0x37];
static unsigned char g_gtmenu_loc_part_tires;
static unsigned char s_ext_b597_1[0xa];
static unsigned char g_gtmenu_loc_spec_labels[0x2];
static unsigned char s_ext_b5a2_1[0x4];
static unsigned char s_ext_b5a2_2[0xf7];
static unsigned char g_gtmenu_loc_price_label;
static unsigned char s_ext_b69f_1[0x7];
static unsigned char g_gtmenu_loc_drivetrain_label;
static unsigned char s_ext_b6a7_1[0xa];
static unsigned char g_gtmenu_loc_mc_slot1_label[0x2];
static unsigned char s_ext_b6b2_1[0x4];
static unsigned char s_ext_b6b2_2[0xf];
static unsigned char g_gtmenu_loc_mc_slot2_label;
static unsigned char s_ext_b6c7_1[0x14];
static unsigned char g_gtmenu_loc_mc_status_ok[0x4];
static unsigned char s_ext_b6dc_1[0x12];
static unsigned char g_gtmenu_loc_mc_status_err[0x2];
static unsigned char s_ext_b6f2_1[0x4];
static unsigned char s_ext_b6f2_2[0x11];
static unsigned char g_gtmenu_loc_mc_select_gear;
static unsigned char s_ext_b709_1[0x2];
static unsigned char s_ext_b709_2[0x4];
static unsigned char s_ext_b709_3[0xe];
static unsigned char g_gtmenu_loc_mc_select_done[0x2];
static unsigned char s_ext_b71e_1[0x14];
static unsigned char g_gtmenu_loc_mc_please_wait[0x4];
static unsigned char s_ext_b734_1[0xf];
static unsigned char g_gtmenu_loc_mc_to_course_sel;
static unsigned char s_ext_b747_1[0x1b];
static unsigned char g_gtmenu_loc_mc_checking;
static unsigned char s_ext_b763_1[0x4];
static unsigned char s_ext_b763_2[0x19];
static unsigned char g_gtmenu_loc_mc_not_inserted;
static unsigned char s_ext_b781_1[0x2];
static unsigned char s_ext_b781_2[0x4];
static unsigned char s_ext_b781_3[0x1c];
static unsigned char g_gtmenu_loc_mc_comm_failed[0x4];
static unsigned char s_ext_b7a4_1[0x21];
static unsigned char g_gtmenu_loc_mc_unformatted;
static unsigned char s_ext_b7c9_1[0x2];
static unsigned char s_ext_b7c9_2[0x4];
static unsigned char s_ext_b7c9_3[0x1b];
static unsigned char g_gtmenu_loc_mc_loading_data;
static unsigned char s_ext_b7eb_1[0x4];
static unsigned char s_ext_b7eb_2[0x1a];
static unsigned char g_gtmenu_loc_mc_no_game_data[0x2];
static unsigned char s_ext_b80a_1[0x4];
static unsigned char s_ext_b80a_2[0x16];
static unsigned char g_gtmenu_loc_mc_load_failed[0x2];
static unsigned char s_ext_b826_1[0x27];
static unsigned char g_gtmenu_loc_mc_data_corrupt;
static unsigned char s_ext_b84f_1[0x1b];
static unsigned char g_gtmenu_loc_mc_swap_retry_prompt;
static unsigned char s_ext_b86b_1[0x4];
static unsigned char s_ext_b86b_2[0x21];
static unsigned char g_gtmenu_loc_mc_no_garage_cars;
static unsigned char s_ext_b891_1[0x2];
static unsigned char s_ext_b891_2[0x4];
static unsigned char s_ext_b891_3[0x37];
static unsigned char g_gtmenu_loc_trans_at_mt_labels;
static unsigned char s_ext_b8cf_1[0x15];
static unsigned char g_gtmenu_eu_loc_nothing_label;
static unsigned char s_ext_b8e5_1[0x2];
static unsigned char s_ext_b8e5_2[0x1be];
static unsigned char g_gtmenu_loc_part_driveshaft[0x2];
static unsigned char s_ext_baa6_1[0x1a];
static unsigned char g_gtmenu_loc_part_muffler[0x2];
static unsigned char s_ext_bac2_1[0x4];
static unsigned char s_ext_bac2_2[0x32];
static unsigned char g_gtmenu_loc_part_intercooler[0x2];
static unsigned char s_ext_bafa_1[0x4];
static unsigned char s_ext_bafa_2[0x45];
static unsigned char g_gtmenu_loc_part_computer;
static unsigned char s_ext_bb45_1[0x2];
static unsigned char s_ext_bb45_2[0xf];
static unsigned char g_gtmenu_loc_part_front_stab;
static unsigned char s_ext_bb57_1[0x13];
static unsigned char g_gtmenu_loc_part_rear_stab;
static unsigned char s_ext_bb6b_1[0x4];
static unsigned char s_ext_bb6b_2[0xc6];
static unsigned char g_gtmenu_loc_part_transmission[0x2];
static unsigned char s_ext_bc36_1[0xee];
static unsigned char g_gtmenu_loc_already_owned_label[0x2];
static unsigned char s_ext_bd26_1[0x16];
static unsigned char g_gtmenu_loc_power_unit_label[0x2];
static unsigned char s_ext_bd3e_1[0x4];
static unsigned char g_gtmenu_cursor_target_y[0x4];
static unsigned char g_gtmenu_cursor_cur_x[0x4];
static unsigned char g_gtmenu_nav_rect_count[0x4];
static unsigned char g_gtmenu_cursor_cur_y[0x4];
static unsigned char g_gtmenu_cursor_focused_idx[0x4];
static unsigned char g_gtmenu_nav_rects[0x4];
static unsigned char g_gtmenu_cursor_target_x[0x4];
static unsigned char s_ext_bd5c_1[0x8];
static unsigned char g_gtmenu_browser_config[0x4];
static unsigned char g_gtmenu_gfx_pool_config[0x4];
static unsigned char s_ext_bd6c_1[0x8];
static unsigned char g_gtmenu_page_screen_cfg[0x4];
static unsigned char g_gtmenu_input_viewport_dims[0x4];
static unsigned char g_gtmenu_page_default_bounds[0x8];
static unsigned char g_gtmenu_page_body_font_cfg[0x8];
static unsigned char g_gtmenu_page_h1_font_size[0x4];
static unsigned char g_gtmenu_page_h2_font_size[0x4];
static unsigned char g_gtmenu_page_h3_font_size[0x4];
static unsigned char g_gtmenu_page_h4_font_size[0x4];
static unsigned char g_gtmenu_page_h5_font_size[0x4];
static unsigned char g_gtmenu_page_hr_default_height[0x2];
static unsigned char g_gtmenu_page_table_defaults[0x2];
static unsigned char s_ext_bda6_1[0x28];
static unsigned char g_gtmenu_bg_img_vram_pos[0x8];
static unsigned char g_gtmenu_inline_img_vram_alloc[0xc];
static unsigned char g_gtmenu_glyph_cache_vram_cfg[0x4];
static unsigned char s_ext_bde4_1[0x8c];
static unsigned char g_gtmenu_gamemode_page_name[0x4];
static unsigned char s_ext_be74_1[0x74];
static unsigned char g_gtmenu_nameentry_page_name[0x4];
static unsigned char s_ext_beec_1[0x98];
static unsigned char g_gtmenu_cursor_clip_rects[0x10];
static unsigned char g_gtmenu_cursor_settle_frames[0x2];
static unsigned char g_gtmenu_title_idle_frames[0x2];
static unsigned char g_gtmenu_active_event_handler[0x4];
static unsigned char s_ext_bf9c_1[0x8];
static unsigned char g_gtmenu_prev_page_id[0x2];
static unsigned char g_gtmenu_cur_maker_id[0x2];
static unsigned char g_gtmenu_cur_page_id[0x2];
static unsigned char g_gtmenu_cur_page_sub_id[0x2];
static unsigned char s_ext_bfae_1[0x8];
static unsigned char g_gtmenu_carinfo_perf_stats[0x70];
static unsigned char g_gtmenu_carinfo_car_spec[0x5a];
static unsigned char g_gtmenu_carinfo_car_weight[0x2];
static unsigned char s_ext_c082_1[0x4];
static unsigned char s_ext_c082_2[0x12c];
static unsigned char g_gtmenu_page_layout[0x4];
static unsigned char g_gtmenu_page_doc_list[0x4];
static unsigned char g_gtmenu_page_cursor_state[0x2];
static unsigned char g_gtmenu_page_cursor_y[0x2];
static unsigned char s_ext_c1be_1[0x4];
static unsigned char g_gtmenu_page_parse_flags[0x4];
static unsigned char s_ext_c1c4_1[0x10];
static unsigned char g_gtmenu_page_link_color[0x4];
static unsigned char g_gtmenu_page_alink_color[0x4];
static unsigned char g_gtmenu_page_vlink_color[0x4];
static unsigned char g_gtmenu_page_body_text_color[0x4];
static unsigned char g_gtmenu_page_cur_text_color[0x4];
static unsigned char g_gtmenu_page_bg_color[0x4];
static unsigned char g_gtmenu_page_link_rects[0x8];
static unsigned char g_gtmenu_link_group_list[0x4];
static unsigned char g_gtmenu_link_group_tail[0x4];
static unsigned char g_gtmenu_nav_rects_built[0x4];
static unsigned char g_gtmenu_page_font_width[0x2];
static unsigned char g_gtmenu_page_font_vmetrics[0x2];
static unsigned char s_ext_c206_1[0x4];
static unsigned char g_gtmenu_page_line_margins[0x4];
static unsigned char s_ext_c20c_1[0x10];
static unsigned char g_gtmenu_page_pending_bg_node[0x4];
static unsigned char g_gtmenu_page_prev_drawn_node[0x4];
static unsigned char g_gtmenu_page_last_drawn_nodes[0x1c];
static unsigned char g_gtmenu_hovered_link_cmd[0x4];
static unsigned char s_ext_c244_1[0xc];
static unsigned char g_gtmenu_page_active_table_node[0x4];
static unsigned char g_gtmenu_page_cell_cursor[0xc];
static unsigned char g_gtmenu_page_table_row_counts[0x4];
static unsigned char s_ext_c264_1[0x34];
static unsigned char g_gtmenu_raw_arc_base[0x4];
static unsigned char s_ext_c29c_1[0x8];
static unsigned char g_gtmenu_kanji_font_state[0xc];
static unsigned char g_gtmenu_kanji_font_rgb[0x2];
static unsigned char s_ext_c2b4_1;
static unsigned char g_gtmenu_kanji_font_gpu_code;
static unsigned char s_ext_c2b7_1[0x10];
static unsigned char g_gtmenu_ascii_font_state[0x8];
static unsigned char g_gtmenu_ascii_font_base_clut[0x2];
static unsigned char g_gtmenu_ascii_font_tpage[0x2];
static unsigned char g_gtmenu_ascii_font_color[0x2];
static unsigned char s_ext_c2d4_1;
static unsigned char g_gtmenu_ascii_font_gpu_code;
static unsigned char g_gtmenu_ascii_font_pen_x[0x2];
static unsigned char g_gtmenu_ascii_font_pen_y[0x2];
static unsigned char g_gtmenu_ascii_font_ot_tail[0x4];
static unsigned char g_gtmenu_ascii_font_clut[0x2];
static unsigned char g_gtmenu_ascii_font_id[0x2];
static unsigned char g_gtmenu_ascii_font_cursor_x[0x2];
static unsigned char g_gtmenu_ascii_font_height[0x2];
static unsigned char g_gtmenu_jp_carinfo_page2_htm[0x40];
static unsigned char g_gtmenu_default_pulse_state[0x4];
static unsigned char g_gtmenu_last_html_arc_idx[0x4];
static unsigned char s_ext_c32c_1[0x8];
static unsigned char g_gtmenu_bg_tex_state[0x4];
static unsigned char g_gtmenu_bg_tex_rect[0x4];
static unsigned char s_ext_c33c_1[0x8];
static unsigned char g_gtmenu_bg_fade_state;
static unsigned char g_gtmenu_bg_redraw_flag;
static unsigned char s_ext_c349_1[0x2];
static unsigned char s_ext_c349_2[0x4];
static unsigned char s_ext_c349_3[0x8];
static unsigned char g_gtmenu_cursor_render_state[0x8];
static unsigned char g_gtmenu_cursor_backup_tex[0x4];
static unsigned char g_gtmenu_cursor_backup_y[0x4];
static unsigned char g_gtmenu_cursor_saved_pos[0x8];
static unsigned char g_gtmenu_cursor_vis_flags[0x2];
static unsigned char g_gtmenu_cursor_visible[0x2];
static unsigned char g_gtmenu_input_repeat_cfg[0x4];
static unsigned char s_ext_c374_1[0x4];
static unsigned char g_gtmenu_pointer_x[0x2];
static unsigned char g_gtmenu_pointer_y[0x2];
static unsigned char s_ext_c37e_1[0x8];
static unsigned char g_gtmenu_pointer_min_x[0x2];
static unsigned char g_gtmenu_pointer_min_y[0x2];
static unsigned char g_gtmenu_pointer_max_x[0x2];
static unsigned char g_gtmenu_pointer_max_y[0x2];
static unsigned char s_ext_c38e_1[0x8];
static unsigned char g_gtmenu_cd_dir_sector_buf[0x800];
static unsigned char g_gtmenu_cd_dir_cached_path[0x80];
static unsigned char g_gpu_pkt_pool_size[0x4];
static unsigned char g_gpu_pkt_ptr[0x4];
static unsigned char g_gtmenu_pkt_end[0x8];
static unsigned char g_gpu_pkt_bases[0x8];
static unsigned char g_gtmenu_pkt_pool_idx[0x8];
static unsigned char g_disp_state[0x57];
static unsigned char g_gtmenu_disp_draw0_isbg;
static unsigned char s_ext_cc8f_1[0xa8];
static unsigned char g_gtmenu_disp_mask_state[0x4];
static unsigned char g_gtmenu_disp_vsync_mode[0x4];
static unsigned char g_gtmenu_cd_read_bytes_rem[0x4];
static unsigned char g_gtmenu_cd_cur_sector_lba[0x4];
static unsigned char g_gtmenu_cd_read_dst_ptr[0x8];
static unsigned char g_gtmenu_cd_last_cmd_param[0x4];
static unsigned char g_gtmenu_cd_last_cmd_code[0x4];
static unsigned char g_gtmenu_cd_last_status_word[0x8];
static unsigned char g_gtmenu_loop_vsync_hook[0x4];
static unsigned char g_gtmenu_loop_vblank_count[0x4];
static unsigned char g_gtmenu_loop_hooks_ptr[0x4];
static unsigned char g_gtmenu_loop_frame_ticks[0x4];
static unsigned char s_ext_cd6c_1[0x8];
static unsigned char g_gtmenu_ot_pool[0x14];
static unsigned char g_gtmain_car_loader_tex_limit[0x2];
static unsigned char g_gtmenu_car_file_clut_limit[0x2];
static unsigned char g_gtmenu_car_file_tpages[0x4];
static unsigned char g_gtmenu_car_file_arc_hdr[0x4];
static unsigned char g_gtmenu_car_file_path[0x4];
static unsigned char g_gtmenu_car_file_arc_lba[0x4];
static unsigned char g_gtmenu_car_file_cluts[0x8];
static unsigned char g_gtmenu_cd_toc_entries[0xd0];
static unsigned char g_gtmenu_mc_bios_events[0x20];
static unsigned char g_gtmenu_mc_wait_idle_cb[0x10];
static unsigned char g_gtmenu_pad_dma_buf[0x80];
static unsigned char g_gtmenu_pad_latched_buf;
static unsigned char g_gtmenu_pad_latched_type_byte;
static unsigned char s_ext_cf29_1[0x2];
static unsigned char s_ext_cf29_2[0x4];
static unsigned char s_ext_cf29_3[0x7c];
static unsigned char g_gtmenu_vsync_session_frames[0x4];
static unsigned char g_gtmenu_vsync_tick_counter[0x8];
static unsigned char g_gtmenu_pad_poll_state[0x60];

asm(
    "\t.globl\tg_gtmenu_gtos_player_state\n"
    "\t.globl\tg_gtmenu_intl_gtos_player_state\ng_gtmenu_intl_gtos_player_state = g_gtmenu_gtos_player_state\n"
    "\t.globl\tg_gtmenu_lang_unit_mode\n"
    "\t.globl\tg_gtmenu_save_payload\n"
    "\t.globl\tg_gtmenu_player_credits\n"
    "\t.globl\tg_gtmenu_game_day\n"
    "\t.globl\tg_gtmenu_selected_garage_idx\n"
    "\t.globl\tg_gtmenu_garage_car_count\n"
    "\t.globl\tg_gtmenu_garage_car_prices\n"
    "\t.globl\tg_gtmenu_garage_cars\n"
    "\t.globl\tg_gtmenu_owned_parts_bitfield\n"
    "\t.globl\tg_gtmenu_intl_license_times\n"
    "\t.globl\tg_gtmenu_cup_results\n"
    "\t.globl\tg_gtmenu_player_records_tail\n"
    "\t.globl\toption_bgm_volume\n"
    "\t.globl\toption_se_volume\n"
    "\t.globl\tg_gtmenu_unlock_flags\n"
    "\t.globl\tg_gtmenu_return_entry_mode\n"
    "\t.globl\tg_gtmenu_launch_game_mode\n"
    "\t.globl\tg_gtmenu_eu_loc_str_buf\n"
    "\t.globl\tg_gtmenu_us_loc_str_buf\ng_gtmenu_us_loc_str_buf = g_gtmenu_eu_loc_str_buf\n"
    "\t.globl\tg_gtmenu_loc_part_brake_ctrl\n"
    "\t.globl\tg_gtmenu_loc_part_displacement_up\n"
    "\t.globl\tg_gtmenu_loc_part_port_polish\n"
    "\t.globl\tg_gtmenu_eu_loc_mc_checking_str\n"
    "\t.globl\tg_gtmenu_us_loc_mc_checking_str\ng_gtmenu_us_loc_mc_checking_str = g_gtmenu_eu_loc_mc_checking_str\n"
    "\t.globl\tg_gtmenu_eu_loc_day_fmt\n"
    "\t.globl\tg_gtmenu_loc_champ_info_heading\n"
    "\t.globl\tg_gtmenu_loc_part_brakes\n"
    "\t.globl\tg_gtmenu_loc_part_na_tune\n"
    "\t.globl\tg_gtmenu_loc_part_clutch\n"
    "\t.globl\tg_gtmenu_loc_part_turbo\n"
    "\t.globl\tg_gtmenu_loc_part_suspension\n"
    "\t.globl\tg_gtmenu_loc_part_tires\n"
    "\t.globl\tg_gtmenu_loc_spec_labels\n"
    "\t.globl\tg_gtmenu_loc_price_label\n"
    "\t.globl\tg_gtmenu_loc_drivetrain_label\n"
    "\t.globl\tg_gtmenu_loc_mc_slot1_label\n"
    "\t.globl\tg_gtmenu_loc_mc_slot2_label\n"
    "\t.globl\tg_gtmenu_loc_mc_status_ok\n"
    "\t.globl\tg_gtmenu_loc_mc_status_err\n"
    "\t.globl\tg_gtmenu_loc_mc_select_gear\n"
    "\t.globl\tg_gtmenu_loc_mc_select_done\n"
    "\t.globl\tg_gtmenu_loc_mc_please_wait\n"
    "\t.globl\tg_gtmenu_loc_mc_to_course_sel\n"
    "\t.globl\tg_gtmenu_loc_mc_checking\n"
    "\t.globl\tg_gtmenu_loc_mc_not_inserted\n"
    "\t.globl\tg_gtmenu_loc_mc_comm_failed\n"
    "\t.globl\tg_gtmenu_loc_mc_unformatted\n"
    "\t.globl\tg_gtmenu_loc_mc_loading_data\n"
    "\t.globl\tg_gtmenu_loc_mc_no_game_data\n"
    "\t.globl\tg_gtmenu_loc_mc_load_failed\n"
    "\t.globl\tg_gtmenu_loc_mc_data_corrupt\n"
    "\t.globl\tg_gtmenu_loc_mc_swap_retry_prompt\n"
    "\t.globl\tg_gtmenu_loc_mc_no_garage_cars\n"
    "\t.globl\tg_gtmenu_loc_trans_at_mt_labels\n"
    "\t.globl\tg_gtmenu_eu_loc_nothing_label\n"
    "\t.globl\tg_gtmenu_loc_part_driveshaft\n"
    "\t.globl\tg_gtmenu_loc_part_muffler\n"
    "\t.globl\tg_gtmenu_loc_part_intercooler\n"
    "\t.globl\tg_gtmenu_loc_part_computer\n"
    "\t.globl\tg_gtmenu_loc_part_front_stab\n"
    "\t.globl\tg_gtmenu_loc_part_rear_stab\n"
    "\t.globl\tg_gtmenu_loc_part_transmission\n"
    "\t.globl\tg_gtmenu_loc_already_owned_label\n"
    "\t.globl\tg_gtmenu_loc_power_unit_label\n"
    "\t.globl\tg_gtmenu_cursor_target_y\n"
    "\t.globl\tg_gtmenu_cursor_cur_x\n"
    "\t.globl\tg_gtmenu_nav_rect_count\n"
    "\t.globl\tg_gtmenu_cursor_cur_y\n"
    "\t.globl\tg_gtmenu_cursor_focused_idx\n"
    "\t.globl\tg_gtmenu_nav_rects\n"
    "\t.globl\tg_gtmenu_cursor_target_x\n"
    "\t.globl\tg_gtmenu_browser_config\n"
    "\t.globl\tg_gtmenu_gfx_pool_config\n"
    "\t.globl\tg_gtmenu_page_screen_cfg\n"
    "\t.globl\tg_gtmenu_input_viewport_dims\n"
    "\t.globl\tg_gtmenu_page_default_bounds\n"
    "\t.globl\tg_gtmenu_page_body_font_cfg\n"
    "\t.globl\tg_gtmenu_page_h1_font_size\n"
    "\t.globl\tg_gtmenu_page_h2_font_size\n"
    "\t.globl\tg_gtmenu_page_h3_font_size\n"
    "\t.globl\tg_gtmenu_page_h4_font_size\n"
    "\t.globl\tg_gtmenu_page_h5_font_size\n"
    "\t.globl\tg_gtmenu_page_hr_default_height\n"
    "\t.globl\tg_gtmenu_page_table_defaults\n"
    "\t.globl\tg_gtmenu_bg_img_vram_pos\n"
    "\t.globl\tg_gtmenu_inline_img_vram_alloc\n"
    "\t.globl\tg_gtmenu_glyph_cache_vram_cfg\n"
    "\t.globl\tg_gtmenu_gamemode_page_name\n"
    "\t.globl\tg_gtmenu_nameentry_page_name\n"
    "\t.globl\tg_gtmenu_cursor_clip_rects\n"
    "\t.globl\tg_gtmenu_cursor_settle_frames\n"
    "\t.globl\tg_gtmenu_title_idle_frames\n"
    "\t.globl\tg_gtmenu_active_event_handler\n"
    "\t.globl\tg_gtmenu_eu_active_event_handler\ng_gtmenu_eu_active_event_handler = g_gtmenu_active_event_handler\n"
    "\t.globl\tg_gtmenu_prev_page_id\n"
    "\t.globl\tg_gtmenu_cur_maker_id\n"
    "\t.globl\tg_gtmenu_cur_page_id\n"
    "\t.globl\tg_gtmenu_eu_cur_page_id\ng_gtmenu_eu_cur_page_id = g_gtmenu_cur_page_id\n"
    "\t.globl\tg_gtmenu_cur_page_sub_id\n"
    "\t.globl\tg_gtmenu_carinfo_perf_stats\n"
    "\t.globl\tg_gtmenu_carinfo_car_spec\n"
    "\t.globl\tg_gtmenu_carinfo_car_weight\n"
    "\t.globl\tg_gtmenu_page_layout\n"
    "\t.globl\tg_gtmenu_page_doc_list\n"
    "\t.globl\tg_gtmenu_page_cursor_state\n"
    "\t.globl\tg_gtmenu_page_cursor_y\n"
    "\t.globl\tg_gtmenu_page_parse_flags\n"
    "\t.globl\tg_gtmenu_page_link_color\n"
    "\t.globl\tg_gtmenu_page_alink_color\n"
    "\t.globl\tg_gtmenu_page_vlink_color\n"
    "\t.globl\tg_gtmenu_page_body_text_color\n"
    "\t.globl\tg_gtmenu_page_cur_text_color\n"
    "\t.globl\tg_gtmenu_page_bg_color\n"
    "\t.globl\tg_gtmenu_page_link_rects\n"
    "\t.globl\tg_gtmenu_link_group_list\n"
    "\t.globl\tg_gtmenu_link_group_tail\n"
    "\t.globl\tg_gtmenu_nav_rects_built\n"
    "\t.globl\tg_gtmenu_page_font_width\n"
    "\t.globl\tg_gtmenu_page_font_vmetrics\n"
    "\t.globl\tg_gtmenu_page_line_margins\n"
    "\t.globl\tg_gtmenu_page_pending_bg_node\n"
    "\t.globl\tg_gtmenu_page_prev_drawn_node\n"
    "\t.globl\tg_gtmenu_page_last_drawn_nodes\n"
    "\t.globl\tg_gtmenu_hovered_link_cmd\n"
    "\t.globl\tg_gtmenu_page_active_table_node\n"
    "\t.globl\tg_gtmenu_page_cell_cursor\n"
    "\t.globl\tg_gtmenu_page_table_row_counts\n"
    "\t.globl\tg_gtmenu_raw_arc_base\n"
    "\t.globl\tg_gtmenu_eu_raw_arc_base\ng_gtmenu_eu_raw_arc_base = g_gtmenu_raw_arc_base\n"
    "\t.globl\tg_gtmenu_kanji_font_state\n"
    "\t.globl\tg_gtmenu_kanji_font_rgb\n"
    "\t.globl\tg_gtmenu_kanji_font_gpu_code\n"
    "\t.globl\tg_gtmenu_ascii_font_state\n"
    "\t.globl\tg_gtmenu_ascii_font_base_clut\n"
    "\t.globl\tg_gtmenu_ascii_font_tpage\n"
    "\t.globl\tg_gtmenu_ascii_font_color\n"
    "\t.globl\tg_gtmenu_ascii_font_gpu_code\n"
    "\t.globl\tg_gtmenu_ascii_font_pen_x\n"
    "\t.globl\tg_gtmenu_ascii_font_pen_y\n"
    "\t.globl\tg_gtmenu_ascii_font_ot_tail\n"
    "\t.globl\tg_gtmenu_ascii_font_clut\n"
    "\t.globl\tg_gtmenu_ascii_font_id\n"
    "\t.globl\tg_gtmenu_ascii_font_cursor_x\n"
    "\t.globl\tg_gtmenu_ascii_font_height\n"
    "\t.globl\tg_gtmenu_jp_carinfo_page2_htm\n"
    "\t.globl\tg_gtmenu_us_carinfo_page2_name\ng_gtmenu_us_carinfo_page2_name = g_gtmenu_jp_carinfo_page2_htm\n"
    "\t.globl\tg_gtmenu_default_pulse_state\n"
    "\t.globl\tg_gtmenu_last_html_arc_idx\n"
    "\t.globl\tg_gtmenu_bg_tex_state\n"
    "\t.globl\tg_gtmenu_bg_tex_rect\n"
    "\t.globl\tg_gtmenu_bg_fade_state\n"
    "\t.globl\tg_gtmenu_bg_redraw_flag\n"
    "\t.globl\tg_gtmenu_eu_bg_redraw_flag\ng_gtmenu_eu_bg_redraw_flag = g_gtmenu_bg_redraw_flag\n"
    "\t.globl\tg_gtmenu_cursor_render_state\n"
    "\t.globl\tg_gtmenu_cursor_backup_tex\n"
    "\t.globl\tg_gtmenu_cursor_backup_y\n"
    "\t.globl\tg_gtmenu_cursor_saved_pos\n"
    "\t.globl\tg_gtmenu_cursor_vis_flags\n"
    "\t.globl\tg_gtmenu_cursor_visible\n"
    "\t.globl\tg_gtmenu_input_repeat_cfg\n"
    "\t.globl\tg_gtmenu_pointer_x\n"
    "\t.globl\tg_gtmenu_pointer_y\n"
    "\t.globl\tg_gtmenu_pointer_min_x\n"
    "\t.globl\tg_gtmenu_pointer_min_y\n"
    "\t.globl\tg_gtmenu_pointer_max_x\n"
    "\t.globl\tg_gtmenu_pointer_max_y\n"
    "\t.globl\tg_gtmenu_cd_dir_sector_buf\n"
    "\t.globl\tg_gtmenu_cd_dir_cached_path\n"
    "\t.globl\tg_gpu_pkt_pool_size\n"
    "\t.globl\tg_gpu_pkt_ptr\n"
    "\t.globl\tg_gtmenu_pkt_end\n"
    "\t.globl\tg_gpu_pkt_bases\n"
    "\t.globl\tg_gtmenu_pkt_pool_idx\n"
    "\t.globl\tg_disp_state\n"
    "\t.globl\tg_gtmenu_disp_draw0_isbg\n"
    "\t.globl\tg_gtmenu_disp_mask_state\n"
    "\t.globl\tg_gtmenu_disp_vsync_mode\n"
    "\t.globl\tg_gtmenu_cd_read_bytes_rem\n"
    "\t.globl\tg_gtmenu_cd_cur_sector_lba\n"
    "\t.globl\tg_gtmenu_cd_read_dst_ptr\n"
    "\t.globl\tg_gtmenu_cd_last_cmd_param\n"
    "\t.globl\tg_gtmenu_cd_last_cmd_code\n"
    "\t.globl\tg_gtmenu_cd_last_status_word\n"
    "\t.globl\tg_gtmenu_loop_vsync_hook\n"
    "\t.globl\tg_gtmenu_loop_vblank_count\n"
    "\t.globl\tg_gtmenu_loop_hooks_ptr\n"
    "\t.globl\tg_gtmenu_loop_frame_ticks\n"
    "\t.globl\tg_gtmenu_ot_pool\n"
    "\t.globl\tg_gtmain_car_loader_tex_limit\n"
    "\t.globl\tg_gtmenu_car_file_tpage_limit\ng_gtmenu_car_file_tpage_limit = g_gtmain_car_loader_tex_limit\n"
    "\t.globl\tg_gtmenu_car_file_clut_limit\n"
    "\t.globl\tg_gtmain_car_loader_pal_limit\ng_gtmain_car_loader_pal_limit = g_gtmenu_car_file_clut_limit\n"
    "\t.globl\tg_gtmenu_car_file_tpages\n"
    "\t.globl\tg_gtmenu_car_file_arc_hdr\n"
    "\t.globl\tg_gtmenu_car_file_path\n"
    "\t.globl\tg_gtmenu_car_file_arc_lba\n"
    "\t.globl\tg_gtmenu_car_file_cluts\n"
    "\t.globl\tg_gtmenu_cd_toc_entries\n"
    "\t.globl\tg_gtmenu_mc_bios_events\n"
    "\t.globl\tg_gtmenu_mc_wait_idle_cb\n"
    "\t.globl\tg_gtmenu_pad_dma_buf\n"
    "\t.globl\tg_gtmenu_pad_latched_buf\n"
    "\t.globl\tg_gtmenu_pad_latched_type_byte\n"
    "\t.globl\tg_gtmenu_vsync_session_frames\n"
    "\t.globl\tg_gtmenu_vsync_tick_counter\n"
    "\t.globl\tg_gtmenu_pad_poll_state\n"
);
#endif
