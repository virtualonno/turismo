/* Menu shared state buffers. */

static unsigned char g_crt_main_argv[0x8];
static unsigned char g_gtmenu_gtos_player_state[0x40];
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
static unsigned char s_ext_2774_1[0x193c];
static unsigned char g_gtmenu_cup_results[0x4];
static unsigned char s_ext_40b4_1[0x2aa8];
static unsigned char g_gtmenu_player_records_tail[0x90];
static unsigned char g_gtmenu_unlock_flags[0x4];
static unsigned char g_gtmenu_return_entry_mode[0x4];
static unsigned char s_ext_6bf4_1[0x4];
static unsigned char g_gtmenu_launch_game_mode[0x4];
static unsigned char s_ext_6bfc_1[0x47e0];
static unsigned char g_gtmenu_cursor_target_y[0x4];
static unsigned char g_gtmenu_cursor_cur_x[0x4];
static unsigned char g_gtmenu_nav_rect_count[0x4];
static unsigned char g_gtmenu_cursor_cur_y[0x4];
static unsigned char g_gtmenu_cursor_focused_idx[0x4];
static unsigned char g_gtmenu_nav_rects[0x4];
static unsigned char g_gtmenu_cursor_target_x[0x10];
static unsigned char g_gtmenu_browser_config[0x4];
static unsigned char g_gtmenu_gfx_pool_config[0x4];
static unsigned char s_ext_b40c_1[0x8];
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
static unsigned char s_ext_b446_1[0x28];
static unsigned char g_gtmenu_bg_img_vram_pos[0x8];
static unsigned char g_gtmenu_inline_img_vram_alloc[0xc];
static unsigned char g_gtmenu_glyph_cache_vram_cfg[0x4];
static unsigned char s_ext_b484_1[0x8c];
static unsigned char g_gtmenu_gamemode_page_name[0x4];
static unsigned char s_ext_b514_1[0x74];
static unsigned char g_gtmenu_nameentry_page_name[0x4];
static unsigned char s_ext_b58c_1[0x98];
static unsigned char g_gtmenu_cursor_clip_rects[0x10];
static unsigned char g_gtmenu_cursor_settle_frames[0x2];
static unsigned char g_gtmenu_title_idle_frames[0x2];
static unsigned char g_gtmenu_active_event_handler[0x4];
static unsigned char s_ext_b63c_1[0x8];
static unsigned char g_gtmenu_prev_page_id[0x2];
static unsigned char g_gtmenu_cur_maker_id[0x2];
static unsigned char g_gtmenu_cur_page_id[0x2];
static unsigned char g_gtmenu_cur_page_sub_id[0x2];
static unsigned char s_ext_b64e_1[0x8];
static unsigned char g_gtmenu_carinfo_perf_stats[0x70];
static unsigned char g_gtmenu_carinfo_car_spec[0x5a];
static unsigned char g_gtmenu_carinfo_car_weight[0x2];
static unsigned char s_ext_b722_1[0x4];
static unsigned char s_ext_b722_2[0x12c];
static unsigned char g_gtmenu_page_layout[0x4];
static unsigned char g_gtmenu_page_doc_list[0x4];
static unsigned char g_gtmenu_page_cursor_state[0x2];
static unsigned char g_gtmenu_page_cursor_y[0x2];
static unsigned char s_ext_b85e_1[0x4];
static unsigned char g_gtmenu_page_parse_flags[0x4];
static unsigned char s_ext_b864_1[0x10];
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
static unsigned char s_ext_b8a6_1[0x4];
static unsigned char g_gtmenu_page_line_margins[0x4];
static unsigned char s_ext_b8ac_1[0x10];
static unsigned char g_gtmenu_page_pending_bg_node[0x4];
static unsigned char g_gtmenu_page_prev_drawn_node[0x4];
static unsigned char g_gtmenu_page_last_drawn_nodes[0x1c];
static unsigned char g_gtmenu_hovered_link_cmd[0x4];
static unsigned char s_ext_b8e4_1[0xc];
static unsigned char g_gtmenu_page_active_table_node[0x4];
static unsigned char g_gtmenu_page_cell_cursor[0xc];
static unsigned char g_gtmenu_page_table_row_counts[0x4];
static unsigned char s_ext_b904_1[0x34];
static unsigned char g_gtmenu_raw_arc_base[0x4];
static unsigned char s_ext_b93c_1[0x8];
static unsigned char g_gtmenu_kanji_font_state[0xc];
static unsigned char g_gtmenu_kanji_font_rgb[0x2];
static unsigned char s_ext_b954_1;
static unsigned char g_gtmenu_kanji_font_gpu_code;
static unsigned char s_ext_b957_1[0x10];
static unsigned char g_gtmenu_ascii_font_state[0x8];
static unsigned char g_gtmenu_ascii_font_base_clut[0x2];
static unsigned char g_gtmenu_ascii_font_tpage[0x2];
static unsigned char g_gtmenu_ascii_font_color[0x2];
static unsigned char s_ext_b974_1;
static unsigned char g_gtmenu_ascii_font_gpu_code;
static unsigned char g_gtmenu_ascii_font_pen_x[0x2];
static unsigned char g_gtmenu_ascii_font_pen_y[0x2];
static unsigned char g_gtmenu_ascii_font_ot_tail[0x4];
static unsigned char g_gtmenu_ascii_font_clut[0x2];
static unsigned char g_gtmenu_ascii_font_id[0x2];
static unsigned char g_gtmenu_ascii_font_cursor_x[0x2];
static unsigned char g_gtmenu_ascii_font_height[0x2];
static unsigned char g_gtmenu_jp_pulse_init_state[0x4];
static unsigned char g_gtmenu_last_html_arc_idx[0x4];
static unsigned char s_ext_b98c_1[0x8];
static unsigned char g_gtmenu_bg_tex_state[0x4];
static unsigned char g_gtmenu_bg_tex_rect[0x4];
static unsigned char s_ext_b99c_1[0x8];
static unsigned char g_gtmenu_bg_fade_state;
static unsigned char g_gtmenu_bg_redraw_flag;
static unsigned char s_ext_b9a9_1[0x2];
static unsigned char s_ext_b9a9_2[0x4];
static unsigned char s_ext_b9a9_3[0x8];
static unsigned char g_gtmenu_cursor_render_state[0x8];
static unsigned char g_gtmenu_cursor_backup_tex[0x4];
static unsigned char g_gtmenu_cursor_backup_y[0x4];
static unsigned char g_gtmenu_cursor_saved_pos[0x8];
static unsigned char g_gtmenu_cursor_vis_flags[0x2];
static unsigned char g_gtmenu_cursor_visible[0x2];
static unsigned char g_gtmenu_input_repeat_cfg[0x4];
static unsigned char s_ext_b9d4_1[0x4];
static unsigned char g_gtmenu_pointer_x[0x2];
static unsigned char g_gtmenu_pointer_y[0x2];
static unsigned char s_ext_b9de_1[0x8];
static unsigned char g_gtmenu_pointer_min_x[0x2];
static unsigned char g_gtmenu_pointer_min_y[0x2];
static unsigned char g_gtmenu_pointer_max_x[0x2];
static unsigned char g_gtmenu_pointer_max_y[0x2];
static unsigned char s_ext_b9ee_1[0x8];
static unsigned char g_gtmenu_cd_dir_sector_buf[0x800];
static unsigned char g_gtmenu_cd_dir_cached_path[0x80];
static unsigned char g_gpu_pkt_pool_size[0x4];
static unsigned char g_gpu_pkt_ptr[0x4];
static unsigned char g_gtmenu_pkt_end[0x8];
static unsigned char g_gpu_pkt_bases[0x8];
static unsigned char g_gtmenu_pkt_pool_idx[0x8];
static unsigned char g_disp_state[0x57];
static unsigned char g_gtmenu_disp_draw0_isbg;
static unsigned char s_ext_c2ef_1[0xa8];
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
static unsigned char s_ext_c3cc_1[0x8];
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
static unsigned char s_ext_c589_1[0x2];
static unsigned char s_ext_c589_2[0x4];
static unsigned char s_ext_c589_3[0x7c];
static unsigned char g_gtmenu_vsync_session_frames[0x4];
static unsigned char g_gtmenu_vsync_tick_counter[0x8];
static unsigned char g_gtmenu_pad_poll_state[0x60];
static unsigned char _padFuncNextPort[0x4];
static unsigned char _padFuncGetTxd[0x4];
static unsigned char _padFuncPort2Info[0x4];
static unsigned char _padFuncClrInfo[0x4];
static unsigned char _padFuncIntGun[0x4];
static unsigned char _padFuncSetGunPort[0x4];
static unsigned char _padFuncGetGunPos[0x4];
static unsigned char _padFuncChkEng[0x4];
static unsigned char _padFuncPtr2Port[0x4];
static unsigned char _padFuncCurrLimit[0x4];
static unsigned char _padFuncSendAuto[0x8];
static unsigned char __CTOR_LIST__[0xc];
static unsigned char __DTOR_LIST__[0x4];

asm(
    "\t.globl\tg_crt_main_argv\n"
    "\t.globl\tg_gtmenu_gtos_player_state\n"
    "\t.globl\tg_gtmenu_save_payload\n"
    "\t.globl\tg_gtmenu_player_credits\n"
    "\t.globl\tg_gtmenu_game_day\n"
    "\t.globl\tg_gtmenu_selected_garage_idx\n"
    "\t.globl\tg_gtmenu_garage_car_count\n"
    "\t.globl\tg_gtmenu_garage_car_prices\n"
    "\t.globl\tg_gtmenu_garage_cars\n"
    "\t.globl\tg_gtmenu_owned_parts_bitfield\n"
    "\t.globl\tg_gtmenu_cup_results\n"
    "\t.globl\tg_gtmenu_player_records_tail\n"
    "\t.globl\tg_gtmenu_unlock_flags\n"
    "\t.globl\tg_gtmenu_return_entry_mode\n"
    "\t.globl\tg_gtmenu_launch_game_mode\n"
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
    "\t.globl\tg_gtmenu_jp_pulse_init_state\n"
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
    "\t.globl\t_padFuncNextPort\n"
    "\t.globl\t_padFuncGetTxd\n"
    "\t.globl\t_padFuncPort2Info\n"
    "\t.globl\t_padFuncClrInfo\n"
    "\t.globl\t_padFuncIntGun\n"
    "\t.globl\t_padFuncSetGunPort\n"
    "\t.globl\t_padFuncGetGunPos\n"
    "\t.globl\t_padFuncChkEng\n"
    "\t.globl\t_padFuncPtr2Port\n"
    "\t.globl\t_padFuncCurrLimit\n"
    "\t.globl\t_padFuncSendAuto\n"
    "\t.globl\t__CTOR_LIST__\n"
    "\t.globl\t__DTOR_LIST__\n"
);
