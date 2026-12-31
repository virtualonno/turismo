/* Menu core state storage. */
#include "gt_config.h"

#if GT_LOCALE_US
static unsigned char g_gtmenu_vs_save_buf_ptr[0x4];
static unsigned char g_gtmenu_vs_state_ptr[0x4];
static unsigned char g_gtmenu_vs_prev_handler[0x4];
static unsigned char g_gtmenu_scroll_list_prev_handler[0x4];
static unsigned char g_gtmenu_us_default_pulse_state[0x4];
static unsigned char g_gtmenu_tune_car_preview_req[0x4];
static unsigned char s_ext_14_1[0x14];
static unsigned char g_gtmenu_tune_part_preview[0x4];
static unsigned char s_ext_2c_1[0x14];
static unsigned char g_gtmenu_tune_spec_before[0x4];
static unsigned char s_ext_44_1[0x184];
static unsigned char g_gtmenu_tune_spec_after[0x4];
static unsigned char s_ext_1cc_1[0x184];
static unsigned char g_gtmenu_tune_stats_before[0x4];
static unsigned char s_ext_354_1[0x6c];
static unsigned char g_gtmenu_tune_stats_after[0x4];
static unsigned char s_ext_3c4_1[0x68];
static unsigned char g_gtmenu_tune_selected_part_ptr[0x4];
static unsigned char g_gtmenu_ot_layer0_node[0x4];
static unsigned char s_ext_434_1[0x14];
static unsigned char g_gtmenu_ot_layer0_ptr[0x4];
static unsigned char g_gtmenu_ot_layer1_node[0x18];
static unsigned char g_gtmenu_ot_layer1_ptr[0x4];
static unsigned char g_gtmenu_ot_layer2_node[0x4];
static unsigned char s_ext_46c_1[0x14];
static unsigned char g_gtmenu_us_overlay_ot_cur[0x4];
static unsigned char g_gtmenu_ot_pool_cfg[0x4];
static unsigned char g_gtmenu_ot_pool_bufs[0x4];
static unsigned char s_ext_48c_1[0x4];
static unsigned char g_gtmenu_pkt_pool_cfg[0x4];
static unsigned char s_ext_494_1[0xc];
static unsigned char g_gtmenu_showroom_car_req[0x4];
static unsigned char s_ext_4a4_1[0x14];
static unsigned char g_gtmenu_car_file_io_buf[0x4];
static unsigned char s_ext_4bc_1[0x3ffc];
static unsigned char g_gtmenu_car_model_mem_buf[0x4];
static unsigned char s_ext_44bc_1[0x7ffc];
static unsigned char g_gtmenu_car_preview_slots[0x4];
static unsigned char s_ext_c4bc_1[0x4bc];
static unsigned char g_gtmenu_car_preview_viewport[0x4];
static unsigned char s_ext_c97c_1[0x4];
static unsigned char g_gtmenu_car_preview_flags[0x4];
static unsigned char s_ext_c984_1[0x4];
static unsigned char g_gtmenu_car_spec_prev_handler[0x4];
static unsigned char g_gtmenu_jp_loaded_logo_name[0x8];
static unsigned char g_gtmenu_jp_carinfo_prev_handler[0x8];
static unsigned char g_gtmenu_jp_carinfo_page1_htm[0x40];
static unsigned char g_gtmenu_jp_carinfo_page3_htm[0x40];
static unsigned char g_gtmenu_confirm_prev_handler[0x4];
static unsigned char g_gtmenu_page_img_cache_names[0x4];
static unsigned char s_ext_ca24_1[0x3c];
static unsigned char g_gtmenu_page_img_cache_vram[0x4];
static unsigned char s_ext_ca64_1[0x83c];
static unsigned char g_gtmenu_glyph_cache_state[0x4];
static unsigned char s_ext_d2a4_1[0x202c];
static unsigned char g_gtmenu_glyph_vram_clear_buf[0x4];
static unsigned char s_ext_f2d4_1[0x7ffc];
static unsigned char g_gtmenu_nav_rect_state[0x4];
static unsigned char g_gtmenu_nav_rect_default_buf[0x19c];
static unsigned char g_gtmenu_html_arc_base[0x4];
static unsigned char s_html_arc_base_body[0x4];
static unsigned char g_gtmenu_html_name_index[0x4];
static unsigned char s_html_name_index_body[0x12c4];
static unsigned char g_gtmenu_html_decomp_buf[0x4];
static unsigned char s_html_decomp_buf_body[0x3fc];
static unsigned char g_gtmenu_frame_draw_event[0x4];
static unsigned char s_frame_draw_event_body[0x14];
static unsigned char g_gtmenu_pad_state_port0[0x4];
static unsigned char s_pad_state_port0_body[0x4c];
static unsigned char g_gtmenu_pad_state_port1[0x4];
static unsigned char s_pad_state_port1_body[0x4c];
static unsigned char g_gtmenu_back_page_name[0x4];
static unsigned char s_back_page_name_body[0x3c];
static unsigned char g_gtmenu_used_sell_car_name[0x4];
static unsigned char s_used_sell_car_name_body[0x7c];
static unsigned char g_gtmenu_carwash_prev_handler[0x4];
static unsigned char g_gtmenu_saveload_buf_ptr[0x8];
static unsigned char g_gtmenu_saveload_state[0x2];
static unsigned char g_gtmenu_saveload_cursor[0x2];
static unsigned char g_gtmenu_saveload_mode[0x2];
static unsigned char g_gtmenu_saveload_page[0x2];
static unsigned char g_gtmenu_saveload_slot[0x2];
static unsigned char g_gtmenu_saveload_mc_req[0x2];
static unsigned char s_saveload_mc_req_body[0x2];
static unsigned char g_gtmenu_saveload_mc_status[0x2];
static unsigned char s_saveload_mc_status_body[0x4];
static unsigned char g_gtmenu_saveload_opt_boxes[0x4];
static unsigned char s_saveload_opt_boxes_body[0x4];
static unsigned char g_gtmenu_saveload_secondary_opt_box[0x4];
static unsigned char s_saveload_secondary_opt_box_body[0x4];
static unsigned char g_gtmenu_saveload_ok_sfx[0x2];
static unsigned char g_gtmenu_saveload_cancel_sfx[0x2];
static unsigned char g_gtmenu_saveload_prev_handler[0x8];
static unsigned char g_gtmenu_race_info_prev_handler[0x4];
static unsigned char g_gtmenu_pad_input_event[0x4];
static unsigned char s_pad_input_event_body[0x14];
static unsigned char g_gtmenu_page_saved_font_size[0x4];
static unsigned char g_sound_voice_state;
static unsigned char g_sound_reverb_active;
static unsigned char g_sound_reverb_dirty[0x2];
static unsigned char s_sound_reverb_dirty_body[0x4];
static unsigned char g_sound_voices[0x3c8];
static unsigned char g_seq_state[0x4];
static unsigned char g_seq_tick_rate[0x4];
static unsigned char s_seq_tick_rate_body[0x2d8];

asm(
    "\t.globl\tg_gtmenu_vs_save_buf_ptr\n"
    "\t.globl\tg_gtmenu_vs_state_ptr\n"
    "\t.globl\tg_gtmenu_vs_prev_handler\n"
    "\t.globl\tg_gtmenu_scroll_list_prev_handler\n"
    "\t.globl\tg_gtmenu_us_default_pulse_state\n"
    "\t.globl\tg_gtmenu_tune_car_preview_req\n"
    "\t.globl\tg_gtmenu_tune_part_preview\n"
    "\t.globl\tg_gtmenu_tune_spec_before\n"
    "\t.globl\tg_gtmenu_tune_spec_after\n"
    "\t.globl\tg_gtmenu_tune_stats_before\n"
    "\t.globl\tg_gtmenu_us_power_before_part\ng_gtmenu_us_power_before_part = g_gtmenu_tune_stats_before\n"
    "\t.globl\tg_gtmenu_tune_stats_after\n"
    "\t.globl\tg_gtmenu_tune_selected_part_ptr\n"
    "\t.globl\tg_gtmenu_ot_layer0_node\n"
    "\t.globl\tg_gtmenu_ot_layer0_ptr\n"
    "\t.globl\tg_gtmenu_ot_layer1_node\n"
    "\t.globl\tg_gtmenu_ot_layer1_ptr\n"
    "\t.globl\tg_gtmenu_ot_layer2_node\n"
    "\t.globl\tg_gtmenu_us_overlay_ot_cur\n"
    "\t.globl\tg_gtmenu_ot_pool_cfg\n"
    "\t.globl\tg_gtmenu_ot_pool_bufs\n"
    "\t.globl\tg_gtmenu_pkt_pool_cfg\n"
    "\t.globl\tg_gtmenu_showroom_car_req\n"
    "\t.globl\tg_gtmenu_car_file_io_buf\n"
    "\t.globl\tg_gtmenu_car_model_mem_buf\n"
    "\t.globl\tg_gtmenu_car_preview_slots\n"
    "\t.globl\tg_gtmenu_car_preview_viewport\n"
    "\t.globl\tg_gtmenu_car_preview_flags\n"
    "\t.globl\tg_gtmenu_car_spec_prev_handler\n"
    "\t.globl\tg_gtmenu_jp_loaded_logo_name\n"
    "\t.globl\tg_gtmenu_us_loaded_logo_name\ng_gtmenu_us_loaded_logo_name = g_gtmenu_jp_loaded_logo_name\n"
    "\t.globl\tg_gtmenu_jp_carinfo_prev_handler\n"
    "\t.globl\tg_gtmenu_us_more_info_prev_handler\ng_gtmenu_us_more_info_prev_handler = g_gtmenu_jp_carinfo_prev_handler\n"
    "\t.globl\tg_gtmenu_jp_carinfo_page1_htm\n"
    "\t.globl\tg_gtmenu_us_carinfo_page1_name\ng_gtmenu_us_carinfo_page1_name = g_gtmenu_jp_carinfo_page1_htm\n"
    "\t.globl\tg_gtmenu_jp_carinfo_page3_htm\n"
    "\t.globl\tg_gtmenu_us_carinfo_page3_name\ng_gtmenu_us_carinfo_page3_name = g_gtmenu_jp_carinfo_page3_htm\n"
    "\t.globl\tg_gtmenu_confirm_prev_handler\n"
    "\t.globl\tg_gtmenu_page_img_cache_names\n"
    "\t.globl\tg_gtmenu_page_img_cache_vram\n"
    "\t.globl\tg_gtmenu_glyph_cache_state\n"
    "\t.globl\tg_gtmenu_glyph_vram_clear_buf\n"
    "\t.globl\tg_gtmenu_nav_rect_state\n"
    "\t.globl\tg_gtmenu_nav_rect_default_buf\n"
    "\t.globl\tg_gtmenu_html_arc_base\n"
    "\t.globl\tg_gtmenu_html_name_index\n"
    "\t.globl\tg_gtmenu_html_decomp_buf\n"
    "\t.globl\tg_gtmenu_frame_draw_event\n"
    "\t.globl\tg_gtmenu_pad_state_port0\n"
    "\t.globl\tg_gtmenu_pad_state_port1\n"
    "\t.globl\tg_gtmenu_back_page_name\n"
    "\t.globl\tg_gtmenu_used_sell_car_name\n"
    "\t.globl\tg_gtmenu_carwash_prev_handler\n"
    "\t.globl\tg_gtmenu_saveload_buf_ptr\n"
    "\t.globl\tg_gtmenu_saveload_state\n"
    "\t.globl\tg_gtmenu_saveload_cursor\n"
    "\t.globl\tg_gtmenu_saveload_mode\n"
    "\t.globl\tg_gtmenu_saveload_page\n"
    "\t.globl\tg_gtmenu_saveload_slot\n"
    "\t.globl\tg_gtmenu_saveload_mc_req\n"
    "\t.globl\tg_gtmenu_saveload_mc_status\n"
    "\t.globl\tg_gtmenu_saveload_opt_boxes\n"
    "\t.globl\tg_gtmenu_saveload_secondary_opt_box\n"
    "\t.globl\tg_gtmenu_saveload_ok_sfx\n"
    "\t.globl\tg_gtmenu_saveload_cancel_sfx\n"
    "\t.globl\tg_gtmenu_saveload_prev_handler\n"
    "\t.globl\tg_gtmenu_race_info_prev_handler\n"
    "\t.globl\tg_gtmenu_pad_input_event\n"
    "\t.globl\tg_gtmenu_page_saved_font_size\n"
    "\t.globl\tg_sound_voice_state\n"
    "\t.globl\tg_sound_reverb_active\n"
    "\t.globl\tg_sound_reverb_dirty\n"
    "\t.globl\tg_sound_voices\n"
    "\t.globl\tg_seq_state\n"
    "\t.globl\tg_seq_tick_rate\n"
);
#else
static unsigned char g_gtmenu_vs_save_buf_ptr[0x4];
static unsigned char g_gtmenu_vs_state_ptr[0x4];
static unsigned char g_gtmenu_vs_prev_handler[0x4];
static unsigned char g_gtmenu_scroll_list_prev_handler[0x4];
static unsigned char g_gtmenu_eu_default_pulse_state[0x4];
static unsigned char g_gtmenu_tune_car_preview_req[0x4];
static unsigned char s_ext_14_1[0x14];
static unsigned char g_gtmenu_tune_part_preview[0x4];
static unsigned char s_ext_2c_1[0x14];
static unsigned char g_gtmenu_tune_spec_before[0x4];
static unsigned char s_ext_44_1[0x184];
static unsigned char g_gtmenu_tune_spec_after[0x4];
static unsigned char s_ext_1cc_1[0x184];
static unsigned char g_gtmenu_tune_stats_before[0x4];
static unsigned char s_ext_354_1[0x6c];
static unsigned char g_gtmenu_tune_stats_after[0x4];
static unsigned char s_ext_3c4_1[0x68];
static unsigned char g_gtmenu_tune_selected_part_ptr[0x4];
static unsigned char g_gtmenu_ot_layer0_node[0x4];
static unsigned char s_ext_434_1[0x14];
static unsigned char g_gtmenu_ot_layer0_ptr[0x4];
static unsigned char g_gtmenu_ot_layer1_node[0x18];
static unsigned char g_gtmenu_ot_layer1_ptr[0x4];
static unsigned char g_gtmenu_ot_layer2_node[0x4];
static unsigned char s_ext_46c_1[0x14];
static unsigned char g_gtmenu_eu_overlay_ot_cur[0x4];
static unsigned char g_gtmenu_ot_pool_cfg[0x4];
static unsigned char g_gtmenu_ot_pool_bufs[0x4];
static unsigned char s_ext_48c_1[0x4];
static unsigned char g_gtmenu_pkt_pool_cfg[0x4];
static unsigned char s_ext_494_1[0xc];
static unsigned char g_gtmenu_showroom_car_req[0x4];
static unsigned char s_ext_4a4_1[0x14];
static unsigned char g_gtmenu_car_file_io_buf[0x4];
static unsigned char s_ext_4bc_1[0x3ffc];
static unsigned char g_gtmenu_car_model_mem_buf[0x4];
static unsigned char s_ext_44bc_1[0x7ffc];
static unsigned char g_gtmenu_car_preview_slots[0x4];
static unsigned char s_ext_c4bc_1[0x4bc];
static unsigned char g_gtmenu_car_preview_viewport[0x4];
static unsigned char s_ext_c97c_1[0x4];
static unsigned char g_gtmenu_car_preview_flags[0x4];
static unsigned char s_ext_c984_1[0x4];
static unsigned char g_gtmenu_car_spec_prev_handler[0x4];
static unsigned char loadedLogoName[0x8];
static unsigned char g_gtmenu_jp_carinfo_prev_handler[0x8];
static unsigned char g_gtmenu_jp_carinfo_page1_htm[0x40];
static unsigned char g_gtmenu_jp_carinfo_page3_htm[0x40];
static unsigned char g_gtmenu_confirm_prev_handler[0x4];
static unsigned char g_gtmenu_page_img_cache_names[0x4];
static unsigned char s_ext_ca24_1[0x3c];
static unsigned char g_gtmenu_page_img_cache_vram[0x4];
static unsigned char s_ext_ca64_1[0x83c];
static unsigned char g_gtmenu_glyph_cache_state[0x4];
static unsigned char s_ext_d2a4_1[0x202c];
static unsigned char g_gtmenu_glyph_vram_clear_buf[0x4];
static unsigned char s_ext_f2d4_1[0x7ffc];
static unsigned char g_gtmenu_nav_rect_state[0x4];
static unsigned char g_gtmenu_nav_rect_default_buf[0x19c];
static unsigned char g_gtmenu_html_arc_base[0x4];
static unsigned char s_html_arc_base_body[0x4];
static unsigned char g_gtmenu_html_name_index[0x4];
static unsigned char s_html_name_index_body[0x12c4];
static unsigned char g_gtmenu_html_decomp_buf[0x4];
static unsigned char s_html_decomp_buf_body[0x3fc];
static unsigned char g_gtmenu_frame_draw_event[0x4];
static unsigned char s_frame_draw_event_body[0x14];
static unsigned char g_gtmenu_pad_state_port0[0x4];
static unsigned char s_pad_state_port0_body[0x4c];
static unsigned char g_gtmenu_pad_state_port1[0x4];
static unsigned char s_pad_state_port1_body[0x4c];
static unsigned char g_gtmenu_back_page_name[0x4];
static unsigned char s_back_page_name_body[0x3c];
static unsigned char g_gtmenu_used_sell_car_name[0x4];
static unsigned char s_used_sell_car_name_body[0x7c];
static unsigned char g_gtmenu_carwash_prev_handler[0x4];
static unsigned char g_gtmenu_saveload_buf_ptr[0x8];
static unsigned char g_gtmenu_saveload_state[0x2];
static unsigned char g_gtmenu_saveload_cursor[0x2];
static unsigned char g_gtmenu_saveload_mode[0x2];
static unsigned char g_gtmenu_saveload_page[0x2];
static unsigned char g_gtmenu_saveload_slot[0x2];
static unsigned char g_gtmenu_saveload_mc_req[0x2];
static unsigned char s_saveload_mc_req_body[0x2];
static unsigned char g_gtmenu_saveload_mc_status[0x2];
static unsigned char s_saveload_mc_status_body[0x4];
static unsigned char g_gtmenu_saveload_opt_boxes[0x4];
static unsigned char s_saveload_opt_boxes_body[0x4];
static unsigned char g_gtmenu_saveload_secondary_opt_box[0x4];
static unsigned char s_saveload_secondary_opt_box_body[0x4];
static unsigned char g_gtmenu_saveload_ok_sfx[0x2];
static unsigned char g_gtmenu_saveload_cancel_sfx[0x2];
static unsigned char g_gtmenu_saveload_prev_handler[0x8];
static unsigned char g_gtmenu_race_info_prev_handler[0x4];
static unsigned char g_gtmenu_pad_input_event[0x4];
static unsigned char s_pad_input_event_body[0x14];
static unsigned char g_gtmenu_page_saved_font_size[0x4];
static unsigned char g_sound_voice_state;
static unsigned char g_sound_reverb_active;
static unsigned char g_sound_reverb_dirty[0x2];
static unsigned char s_sound_reverb_dirty_body[0x4];
static unsigned char g_sound_voices[0x3c8];
static unsigned char g_seq_state[0x4];
static unsigned char g_seq_tick_rate[0x4];
static unsigned char s_seq_tick_rate_body[0x2d8];

asm(
    "\t.globl\tg_gtmenu_vs_save_buf_ptr\n"
    "\t.globl\tg_gtmenu_vs_state_ptr\n"
    "\t.globl\tg_gtmenu_vs_prev_handler\n"
    "\t.globl\tg_gtmenu_scroll_list_prev_handler\n"
    "\t.globl\tg_gtmenu_eu_default_pulse_state\n"
    "\t.globl\tg_gtmenu_tune_car_preview_req\n"
    "\t.globl\tg_gtmenu_tune_part_preview\n"
    "\t.globl\tg_gtmenu_tune_spec_before\n"
    "\t.globl\tg_gtmenu_tune_spec_after\n"
    "\t.globl\tg_gtmenu_tune_stats_before\n"
    "\t.globl\tg_gtmenu_tune_stats_after\n"
    "\t.globl\tg_gtmenu_tune_selected_part_ptr\n"
    "\t.globl\tg_gtmenu_ot_layer0_node\n"
    "\t.globl\tg_gtmenu_ot_layer0_ptr\n"
    "\t.globl\tg_gtmenu_ot_layer1_node\n"
    "\t.globl\tg_gtmenu_ot_layer1_ptr\n"
    "\t.globl\tg_gtmenu_ot_layer2_node\n"
    "\t.globl\tg_gtmenu_eu_overlay_ot_cur\n"
    "\t.globl\tg_gtmenu_ot_pool_cfg\n"
    "\t.globl\tg_gtmenu_ot_pool_bufs\n"
    "\t.globl\tg_gtmenu_pkt_pool_cfg\n"
    "\t.globl\tg_gtmenu_showroom_car_req\n"
    "\t.globl\tg_gtmenu_car_file_io_buf\n"
    "\t.globl\tg_gtmenu_car_model_mem_buf\n"
    "\t.globl\tg_gtmenu_car_preview_slots\n"
    "\t.globl\tg_gtmenu_car_preview_viewport\n"
    "\t.globl\tg_gtmenu_car_preview_flags\n"
    "\t.globl\tg_gtmenu_car_spec_prev_handler\n"
    "\t.globl\tloadedLogoName\n"
    "\t.globl\tg_gtmenu_jp_loaded_logo_name\ng_gtmenu_jp_loaded_logo_name = loadedLogoName\n"
    "\t.globl\tg_gtmenu_jp_carinfo_prev_handler\n"
    "\t.globl\tg_gtmenu_us_more_info_prev_handler\ng_gtmenu_us_more_info_prev_handler = g_gtmenu_jp_carinfo_prev_handler\n"
    "\t.globl\tg_gtmenu_jp_carinfo_page1_htm\n"
    "\t.globl\tg_gtmenu_us_carinfo_page1_name\ng_gtmenu_us_carinfo_page1_name = g_gtmenu_jp_carinfo_page1_htm\n"
    "\t.globl\tg_gtmenu_jp_carinfo_page3_htm\n"
    "\t.globl\tg_gtmenu_us_carinfo_page3_name\ng_gtmenu_us_carinfo_page3_name = g_gtmenu_jp_carinfo_page3_htm\n"
    "\t.globl\tg_gtmenu_confirm_prev_handler\n"
    "\t.globl\tg_gtmenu_page_img_cache_names\n"
    "\t.globl\tg_gtmenu_page_img_cache_vram\n"
    "\t.globl\tg_gtmenu_glyph_cache_state\n"
    "\t.globl\tg_gtmenu_glyph_vram_clear_buf\n"
    "\t.globl\tg_gtmenu_nav_rect_state\n"
    "\t.globl\tg_gtmenu_nav_rect_default_buf\n"
    "\t.globl\tg_gtmenu_html_arc_base\n"
    "\t.globl\tg_gtmenu_html_name_index\n"
    "\t.globl\tg_gtmenu_html_decomp_buf\n"
    "\t.globl\tg_gtmenu_frame_draw_event\n"
    "\t.globl\tg_gtmenu_pad_state_port0\n"
    "\t.globl\tg_gtmenu_pad_state_port1\n"
    "\t.globl\tg_gtmenu_back_page_name\n"
    "\t.globl\tg_gtmenu_used_sell_car_name\n"
    "\t.globl\tg_gtmenu_carwash_prev_handler\n"
    "\t.globl\tg_gtmenu_saveload_buf_ptr\n"
    "\t.globl\tg_gtmenu_saveload_state\n"
    "\t.globl\tg_gtmenu_saveload_cursor\n"
    "\t.globl\tg_gtmenu_saveload_mode\n"
    "\t.globl\tg_gtmenu_saveload_page\n"
    "\t.globl\tg_gtmenu_saveload_slot\n"
    "\t.globl\tg_gtmenu_saveload_mc_req\n"
    "\t.globl\tg_gtmenu_saveload_mc_status\n"
    "\t.globl\tg_gtmenu_saveload_opt_boxes\n"
    "\t.globl\tg_gtmenu_saveload_secondary_opt_box\n"
    "\t.globl\tg_gtmenu_saveload_ok_sfx\n"
    "\t.globl\tg_gtmenu_saveload_cancel_sfx\n"
    "\t.globl\tg_gtmenu_saveload_prev_handler\n"
    "\t.globl\tg_gtmenu_race_info_prev_handler\n"
    "\t.globl\tg_gtmenu_pad_input_event\n"
    "\t.globl\tg_gtmenu_page_saved_font_size\n"
    "\t.globl\tg_sound_voice_state\n"
    "\t.globl\tg_sound_reverb_active\n"
    "\t.globl\tg_sound_reverb_dirty\n"
    "\t.globl\tg_sound_voices\n"
    "\t.globl\tg_seq_state\n"
    "\t.globl\tg_seq_tick_rate\n"
);
#endif
