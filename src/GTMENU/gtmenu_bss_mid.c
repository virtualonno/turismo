/* GTMENU Western middle .bss globals. */
#include "bss_layout.h"
#include "spu_voice.h"
#include "sequencer.h"

BSS_ASSERT(sizeof(struct SpuVoiceState) == 968);
BSS_ASSERT(sizeof(struct GtosSequencer) == 724);

struct GtmenuMidBssWest {
    unsigned char g_gtmenu_carinfo_dealer_offer[0x18];
    unsigned char g_gtmenu_carinfo_garage_item[0x18];
    char g_gtmenu_carinfo_confirm_text[0x80];
    char g_gtmenu_carinfo_color_names[0x400];
    char g_gtmenu_carinfo_car_record[0x22];
    unsigned short g_gtmenu_carinfo_racemod_flag;
    unsigned char bss_padding_1[0x3c];
    unsigned char g_gtmenu_carinfo_model_rect[0x8];
    int g_gtmenu_img_arc_toc_ptr;
    int g_gtmenu_img_arc_base_lba;
    unsigned char g_gtmenu_img_name_index[0x12c8];
    int g_gtmenu_img_arc_header;
    unsigned char bss_padding_2[0x4];
    int g_gtmenu_seq_arc_base_ptr;
    unsigned char bss_padding_3[0x4];
    unsigned char g_gtmenu_seq_name_index[0x80];
    unsigned char g_gtmenu_widget_list[0x8];
    int g_gtmenu_hovered_widget;
    unsigned char bss_padding_4[0x4];
    void *g_gtmenu_vs_save_buf_ptr;
    int g_gtmenu_vs_state_ptr;
    int g_gtmenu_vs_prev_handler;
    int g_gtmenu_scroll_list_prev_handler;
    char g_gtmenu_us_default_pulse_state[0x4];
    unsigned char g_gtmenu_tune_car_preview_req[0x18];
    unsigned char g_gtmenu_tune_part_preview[0x18];
    char g_gtmenu_tune_spec_before[0x188];
    char g_gtmenu_tune_spec_after[0x188];
    char g_gtmenu_tune_stats_before[0x70];
    int g_gtmenu_tune_stats_after;
    unsigned char bss_padding_5[0x68];
    void *g_gtmenu_tune_selected_part_ptr;
    char g_gtmenu_ot_layer0_node[0x18];
    int g_gtmenu_ot_layer0_ptr;
    char g_gtmenu_ot_layer1_node[0x18];
    int g_gtmenu_ot_layer1_ptr;
    char g_gtmenu_ot_layer2_node[0x18];
    int g_gtmenu_us_overlay_ot_cur;
    unsigned char g_gtmenu_ot_pool_cfg[0x4];
    unsigned char g_gtmenu_ot_pool_bufs[0x8];
    unsigned char g_gtmenu_pkt_pool_cfg[0x10];
    unsigned char g_gtmenu_showroom_car_req[0x18];
    char g_gtmenu_car_file_io_buf[0x4000];
    char g_gtmenu_car_model_mem_buf[0x8000];
    unsigned char g_gtmenu_car_preview_slots[0x4c0];
    unsigned char g_gtmenu_car_preview_viewport[0x8];
    int g_gtmenu_car_preview_flags;
    unsigned char bss_padding_6[0x4];
    int g_gtmenu_car_spec_prev_handler;
    char g_gtmenu_jp_loaded_logo_name[0x8];
    int g_gtmenu_jp_carinfo_prev_handler;
    unsigned char bss_padding_7[0x4];
    char g_gtmenu_jp_carinfo_page1_htm[0x40];
    char g_gtmenu_jp_carinfo_page3_htm[0x40];
    unsigned char g_gtmenu_confirm_prev_handler[0x4];
    char g_gtmenu_page_img_cache_names[0x40];
    int g_gtmenu_page_img_cache_vram;
    unsigned char bss_padding_8[0x83c];
    char g_gtmenu_glyph_cache_state[0x2030];
    char g_gtmenu_glyph_vram_clear_buf[0x8000];
    int g_gtmenu_nav_rect_state;
    char g_gtmenu_nav_rect_default_buf[0x19c];
    int g_gtmenu_html_arc_base;
    unsigned char bss_padding_9[0x4];
    unsigned char g_gtmenu_html_name_index[0x12c8];
    char g_gtmenu_html_decomp_buf[0x400];
    unsigned char g_gtmenu_frame_draw_event[0x18];
    char g_gtmenu_pad_state_port0[0x50];
    char g_gtmenu_pad_state_port1[0x50];
    char g_gtmenu_back_page_name[0x40];
    char g_gtmenu_used_sell_car_name[0x80];
    int g_gtmenu_carwash_prev_handler;
    int g_gtmenu_saveload_buf_ptr;
    unsigned char bss_padding_10[0x4];
    unsigned char g_gtmenu_saveload_state[0x2];
    unsigned char g_gtmenu_saveload_cursor[0x2];
    unsigned char g_gtmenu_saveload_mode[0x2];
    unsigned char g_gtmenu_saveload_page[0x2];
    unsigned char g_gtmenu_saveload_slot[0x2];
    unsigned char g_gtmenu_saveload_mc_req[0x4];
    unsigned char g_gtmenu_saveload_mc_status[0x6];
    char g_gtmenu_saveload_opt_boxes[0x8];
    char g_gtmenu_saveload_opt_box_second[0x8];
    unsigned char g_gtmenu_saveload_ok_sfx[0x2];
    short g_gtmenu_saveload_cancel_sfx;
    int g_gtmenu_saveload_prev_handler;
    unsigned char bss_padding_11[0x4];
    int g_gtmenu_race_info_prev_handler;
    unsigned char g_gtmenu_pad_input_event[0x18];
    unsigned char g_gtmenu_page_saved_font_size[0x4];
    struct { struct SpuVoiceState state; unsigned char tail_gap[8]; } spu_voice_mgr;
    struct { struct GtosSequencer state; unsigned char tail_gap[12]; } sequencer;
    unsigned char bss_padding_12[0x8];
    unsigned char g_gtmenu_end_screen_ot_slice[0x10];
    int g_gtmenu_end_screen_ot_cur;
    unsigned char bss_padding_13[0x4];
    void *g_gtmenu_cd_ring_sector_ptrs;
    int g_gtmenu_cd_ring_cur_dst;
    int g_gtmenu_cd_ring_slot_idx;
    int g_gtmenu_cd_ring_buffered_count;
    int g_gtmenu_cd_ring_sectors_left;
    char g_gtmenu_carinf_file_path_buf[0x10];
    int g_gtmenu_mc_open_fd;
};
BSS_ASSERT(sizeof(struct GtmenuMidBssWest) == 0x1ac98);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuMidBssWest, g_gtmenu_carinfo_dealer_offer) == 0x0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuMidBssWest, g_gtmenu_img_name_index) == 0x520);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuMidBssWest, g_gtmenu_car_file_io_buf) == 0x1d44);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuMidBssWest, g_gtmenu_car_model_mem_buf) == 0x5d44);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuMidBssWest, g_gtmenu_glyph_cache_state) == 0xeb2c);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuMidBssWest, g_gtmenu_glyph_vram_clear_buf) == 0x10b5c);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuMidBssWest, g_gtmenu_html_name_index) == 0x18d04);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuMidBssWest, spu_voice_mgr) == 0x1a5a0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuMidBssWest, sequencer) == 0x1a970);

static struct GtmenuMidBssWest s_gtmenu_mid_bss;

asm(
#ifdef VERSION_US
    "\t.globl\tg_gtmenu_carinfo_dealer_offer\ng_gtmenu_carinfo_dealer_offer = s_gtmenu_mid_bss\n"
    "\t.globl\tg_gtmenu_carinfo_garage_item\ng_gtmenu_carinfo_garage_item = s_gtmenu_mid_bss + 0x18\n"
    "\t.globl\tg_gtmenu_carinfo_confirm_text\ng_gtmenu_carinfo_confirm_text = s_gtmenu_mid_bss + 0x30\n"
    "\t.globl\tg_gtmenu_carinfo_color_names\ng_gtmenu_carinfo_color_names = s_gtmenu_mid_bss + 0xb0\n"
    "\t.globl\tg_gtmenu_carinfo_car_record\ng_gtmenu_carinfo_car_record = s_gtmenu_mid_bss + 0x4b0\n"
    "\t.globl\tg_gtmenu_carinfo_racemod_flag\ng_gtmenu_carinfo_racemod_flag = s_gtmenu_mid_bss + 0x4d2\n"
    "\t.globl\tg_gtmenu_carinfo_model_rect\ng_gtmenu_carinfo_model_rect = s_gtmenu_mid_bss + 0x510\n"
    "\t.globl\tg_gtmenu_img_arc_toc_ptr\ng_gtmenu_img_arc_toc_ptr = s_gtmenu_mid_bss + 0x518\n"
    "\t.globl\tg_gtmenu_img_arc_base_lba\ng_gtmenu_img_arc_base_lba = s_gtmenu_mid_bss + 0x51c\n"
    "\t.globl\tg_gtmenu_img_name_index\ng_gtmenu_img_name_index = s_gtmenu_mid_bss + 0x520\n"
    "\t.globl\tg_gtmenu_img_arc_header\ng_gtmenu_img_arc_header = s_gtmenu_mid_bss + 0x17e8\n"
    "\t.globl\tg_gtmenu_seq_arc_base_ptr\ng_gtmenu_seq_arc_base_ptr = s_gtmenu_mid_bss + 0x17f0\n"
    "\t.globl\tg_gtmenu_seq_name_index\ng_gtmenu_seq_name_index = s_gtmenu_mid_bss + 0x17f8\n"
    "\t.globl\tg_gtmenu_widget_list\ng_gtmenu_widget_list = s_gtmenu_mid_bss + 0x1878\n"
    "\t.globl\tg_gtmenu_hovered_widget\ng_gtmenu_hovered_widget = s_gtmenu_mid_bss + 0x1880\n"
    "\t.globl\tg_gtmenu_vs_save_buf_ptr\ng_gtmenu_vs_save_buf_ptr = s_gtmenu_mid_bss + 0x1888\n"
    "\t.globl\tg_gtmenu_vs_state_ptr\ng_gtmenu_vs_state_ptr = s_gtmenu_mid_bss + 0x188c\n"
    "\t.globl\tg_gtmenu_us_vs_screen_state\ng_gtmenu_us_vs_screen_state = g_gtmenu_vs_state_ptr\n"
    "\t.globl\tg_gtmenu_vs_prev_handler\ng_gtmenu_vs_prev_handler = s_gtmenu_mid_bss + 0x1890\n"
    "\t.globl\tg_gtmenu_us_vs_prev_handler\ng_gtmenu_us_vs_prev_handler = g_gtmenu_vs_prev_handler\n"
    "\t.globl\tg_gtmenu_scroll_list_prev_handler\ng_gtmenu_scroll_list_prev_handler = s_gtmenu_mid_bss + 0x1894\n"
    "\t.globl\tg_gtmenu_us_default_pulse_state\ng_gtmenu_us_default_pulse_state = s_gtmenu_mid_bss + 0x1898\n"
    "\t.globl\tg_gtmenu_tune_car_preview_req\ng_gtmenu_tune_car_preview_req = s_gtmenu_mid_bss + 0x189c\n"
    "\t.globl\tg_gtmenu_tune_part_preview\ng_gtmenu_tune_part_preview = s_gtmenu_mid_bss + 0x18b4\n"
    "\t.globl\tg_gtmenu_tune_spec_before\ng_gtmenu_tune_spec_before = s_gtmenu_mid_bss + 0x18cc\n"
    "\t.globl\tg_gtmenu_tune_spec_after\ng_gtmenu_tune_spec_after = s_gtmenu_mid_bss + 0x1a54\n"
    "\t.globl\tg_gtmenu_tune_stats_before\ng_gtmenu_tune_stats_before = s_gtmenu_mid_bss + 0x1bdc\n"
    "\t.globl\tg_gtmenu_us_power_before_part\ng_gtmenu_us_power_before_part = g_gtmenu_tune_stats_before\n"
    "\t.globl\tg_gtmenu_tune_stats_after\ng_gtmenu_tune_stats_after = s_gtmenu_mid_bss + 0x1c4c\n"
    "\t.globl\tg_gtmenu_us_power_after_part\ng_gtmenu_us_power_after_part = g_gtmenu_tune_stats_after\n"
    "\t.globl\tg_gtmenu_tune_selected_part_ptr\ng_gtmenu_tune_selected_part_ptr = s_gtmenu_mid_bss + 0x1cb8\n"
    "\t.globl\tg_gtmenu_ot_layer0_node\ng_gtmenu_ot_layer0_node = s_gtmenu_mid_bss + 0x1cbc\n"
    "\t.globl\tg_gtmenu_ot_layer0_ptr\ng_gtmenu_ot_layer0_ptr = s_gtmenu_mid_bss + 0x1cd4\n"
    "\t.globl\tg_gtmenu_ot_layer1_node\ng_gtmenu_ot_layer1_node = s_gtmenu_mid_bss + 0x1cd8\n"
    "\t.globl\tg_gtmenu_ot_layer1_ptr\ng_gtmenu_ot_layer1_ptr = s_gtmenu_mid_bss + 0x1cf0\n"
    "\t.globl\tg_gtmenu_ot_layer2_node\ng_gtmenu_ot_layer2_node = s_gtmenu_mid_bss + 0x1cf4\n"
    "\t.globl\tg_gtmenu_us_overlay_ot_cur\ng_gtmenu_us_overlay_ot_cur = s_gtmenu_mid_bss + 0x1d0c\n"
    "\t.globl\tg_gtmenu_ot_pool_cfg\ng_gtmenu_ot_pool_cfg = s_gtmenu_mid_bss + 0x1d10\n"
    "\t.globl\tg_gtmenu_ot_pool_bufs\ng_gtmenu_ot_pool_bufs = s_gtmenu_mid_bss + 0x1d14\n"
    "\t.globl\tg_gtmenu_pkt_pool_cfg\ng_gtmenu_pkt_pool_cfg = s_gtmenu_mid_bss + 0x1d1c\n"
    "\t.globl\tg_gtmenu_showroom_car_req\ng_gtmenu_showroom_car_req = s_gtmenu_mid_bss + 0x1d2c\n"
    "\t.globl\tg_gtmenu_car_file_io_buf\ng_gtmenu_car_file_io_buf = s_gtmenu_mid_bss + 0x1d44\n"
    "\t.globl\tg_gtmenu_car_model_mem_buf\ng_gtmenu_car_model_mem_buf = s_gtmenu_mid_bss + 0x5d44\n"
    "\t.globl\tg_gtmenu_car_preview_slots\ng_gtmenu_car_preview_slots = s_gtmenu_mid_bss + 0xdd44\n"
    "\t.globl\tg_gtmenu_car_preview_viewport\ng_gtmenu_car_preview_viewport = s_gtmenu_mid_bss + 0xe204\n"
    "\t.globl\tg_gtmenu_car_preview_flags\ng_gtmenu_car_preview_flags = s_gtmenu_mid_bss + 0xe20c\n"
    "\t.globl\tg_gtmenu_car_spec_prev_handler\ng_gtmenu_car_spec_prev_handler = s_gtmenu_mid_bss + 0xe214\n"
    "\t.globl\tg_gtmenu_jp_loaded_logo_name\ng_gtmenu_jp_loaded_logo_name = s_gtmenu_mid_bss + 0xe218\n"
    "\t.globl\tg_gtmenu_us_loaded_logo_name\ng_gtmenu_us_loaded_logo_name = g_gtmenu_jp_loaded_logo_name\n"
    "\t.globl\tg_gtmenu_jp_carinfo_prev_handler\ng_gtmenu_jp_carinfo_prev_handler = s_gtmenu_mid_bss + 0xe220\n"
    "\t.globl\tg_gtmenu_us_more_info_prev_handler\ng_gtmenu_us_more_info_prev_handler = g_gtmenu_jp_carinfo_prev_handler\n"
    "\t.globl\tg_gtmenu_jp_carinfo_page1_htm\ng_gtmenu_jp_carinfo_page1_htm = s_gtmenu_mid_bss + 0xe228\n"
    "\t.globl\tg_gtmenu_us_carinfo_page1_name\ng_gtmenu_us_carinfo_page1_name = g_gtmenu_jp_carinfo_page1_htm\n"
    "\t.globl\tg_gtmenu_jp_carinfo_page3_htm\ng_gtmenu_jp_carinfo_page3_htm = s_gtmenu_mid_bss + 0xe268\n"
    "\t.globl\tg_gtmenu_us_carinfo_page3_name\ng_gtmenu_us_carinfo_page3_name = g_gtmenu_jp_carinfo_page3_htm\n"
    "\t.globl\tg_gtmenu_confirm_prev_handler\ng_gtmenu_confirm_prev_handler = s_gtmenu_mid_bss + 0xe2a8\n"
    "\t.globl\tg_gtmenu_page_img_cache_names\ng_gtmenu_page_img_cache_names = s_gtmenu_mid_bss + 0xe2ac\n"
    "\t.globl\tg_gtmenu_page_img_cache_vram\ng_gtmenu_page_img_cache_vram = s_gtmenu_mid_bss + 0xe2ec\n"
    "\t.globl\tg_gtmenu_glyph_cache_state\ng_gtmenu_glyph_cache_state = s_gtmenu_mid_bss + 0xeb2c\n"
    "\t.globl\tg_gtmenu_glyph_vram_clear_buf\ng_gtmenu_glyph_vram_clear_buf = s_gtmenu_mid_bss + 0x10b5c\n"
    "\t.globl\tg_gtmenu_nav_rect_state\ng_gtmenu_nav_rect_state = s_gtmenu_mid_bss + 0x18b5c\n"
    "\t.globl\tg_gtmenu_nav_rect_default_buf\ng_gtmenu_nav_rect_default_buf = s_gtmenu_mid_bss + 0x18b60\n"
    "\t.globl\tg_gtmenu_html_arc_base\ng_gtmenu_html_arc_base = s_gtmenu_mid_bss + 0x18cfc\n"
    "\t.globl\tg_gtmenu_html_name_index\ng_gtmenu_html_name_index = s_gtmenu_mid_bss + 0x18d04\n"
    "\t.globl\tg_gtmenu_html_decomp_buf\ng_gtmenu_html_decomp_buf = s_gtmenu_mid_bss + 0x19fcc\n"
    "\t.globl\tg_gtmenu_frame_draw_event\ng_gtmenu_frame_draw_event = s_gtmenu_mid_bss + 0x1a3cc\n"
    "\t.globl\tg_gtmenu_pad_state_port0\ng_gtmenu_pad_state_port0 = s_gtmenu_mid_bss + 0x1a3e4\n"
    "\t.globl\tg_gtmenu_pad_state_port1\ng_gtmenu_pad_state_port1 = s_gtmenu_mid_bss + 0x1a434\n"
    "\t.globl\tg_gtmenu_back_page_name\ng_gtmenu_back_page_name = s_gtmenu_mid_bss + 0x1a484\n"
    "\t.globl\tg_gtmenu_used_sell_car_name\ng_gtmenu_used_sell_car_name = s_gtmenu_mid_bss + 0x1a4c4\n"
    "\t.globl\tg_gtmenu_carwash_prev_handler\ng_gtmenu_carwash_prev_handler = s_gtmenu_mid_bss + 0x1a544\n"
    "\t.globl\tg_gtmenu_saveload_buf_ptr\ng_gtmenu_saveload_buf_ptr = s_gtmenu_mid_bss + 0x1a548\n"
    "\t.globl\tg_gtmenu_us_saveload_work_buf\ng_gtmenu_us_saveload_work_buf = g_gtmenu_saveload_buf_ptr\n"
    "\t.globl\tg_gtmenu_saveload_state\ng_gtmenu_saveload_state = s_gtmenu_mid_bss + 0x1a550\n"
    "\t.globl\tg_gtmenu_saveload_cursor\ng_gtmenu_saveload_cursor = s_gtmenu_mid_bss + 0x1a552\n"
    "\t.globl\tg_gtmenu_saveload_mode\ng_gtmenu_saveload_mode = s_gtmenu_mid_bss + 0x1a554\n"
    "\t.globl\tg_gtmenu_saveload_page\ng_gtmenu_saveload_page = s_gtmenu_mid_bss + 0x1a556\n"
    "\t.globl\tg_gtmenu_saveload_slot\ng_gtmenu_saveload_slot = s_gtmenu_mid_bss + 0x1a558\n"
    "\t.globl\tg_gtmenu_saveload_mc_req\ng_gtmenu_saveload_mc_req = s_gtmenu_mid_bss + 0x1a55a\n"
    "\t.globl\tg_gtmenu_us_saveload_mc_req\ng_gtmenu_us_saveload_mc_req = g_gtmenu_saveload_mc_req\n"
    "\t.globl\tg_gtmenu_saveload_mc_status\ng_gtmenu_saveload_mc_status = s_gtmenu_mid_bss + 0x1a55e\n"
    "\t.globl\tg_gtmenu_saveload_opt_boxes\ng_gtmenu_saveload_opt_boxes = s_gtmenu_mid_bss + 0x1a564\n"
    "\t.globl\tg_gtmenu_saveload_opt_box1\ng_gtmenu_saveload_opt_box1 = s_gtmenu_mid_bss + 0x1a56c\n"
    "\t.globl\tg_gtmenu_saveload_ok_sfx\ng_gtmenu_saveload_ok_sfx = s_gtmenu_mid_bss + 0x1a574\n"
    "\t.globl\tg_gtmenu_saveload_cancel_sfx\ng_gtmenu_saveload_cancel_sfx = s_gtmenu_mid_bss + 0x1a576\n"
    "\t.globl\tg_gtmenu_saveload_prev_handler\ng_gtmenu_saveload_prev_handler = s_gtmenu_mid_bss + 0x1a578\n"
    "\t.globl\tg_gtmenu_us_saveload_prev_handler\ng_gtmenu_us_saveload_prev_handler = g_gtmenu_saveload_prev_handler\n"
    "\t.globl\tg_gtmenu_race_info_prev_handler\ng_gtmenu_race_info_prev_handler = s_gtmenu_mid_bss + 0x1a580\n"
    "\t.globl\tg_gtmenu_pad_input_event\ng_gtmenu_pad_input_event = s_gtmenu_mid_bss + 0x1a584\n"
    "\t.globl\tg_gtmenu_page_saved_font_size\ng_gtmenu_page_saved_font_size = s_gtmenu_mid_bss + 0x1a59c\n"
    "\t.globl\tg_gtmenu_spu_voice_state\ng_gtmenu_spu_voice_state = s_gtmenu_mid_bss + 0x1a5a0\n"
    "\t.globl\tg_gtmenu_spu_voice_pad_byte\ng_gtmenu_spu_voice_pad_byte = s_gtmenu_mid_bss + 0x1a5a1\n"
    "\t.globl\tg_gtmenu_spu_reverb_dirty\ng_gtmenu_spu_reverb_dirty = s_gtmenu_mid_bss + 0x1a5a2\n"
    "\t.globl\tg_gtmenu_spu_voices\ng_gtmenu_spu_voices = s_gtmenu_mid_bss + 0x1a5a8\n"
    "\t.globl\tg_gtmenu_seq_engine_state\ng_gtmenu_seq_engine_state = s_gtmenu_mid_bss + 0x1a970\n"
    "\t.globl\tg_gtmenu_seq_tick_rate\ng_gtmenu_seq_tick_rate = s_gtmenu_mid_bss + 0x1a974\n"
    "\t.globl\tg_gtmenu_end_screen_ot_slice\ng_gtmenu_end_screen_ot_slice = s_gtmenu_mid_bss + 0x1ac58\n"
    "\t.globl\tg_gtmenu_end_screen_ot_cur\ng_gtmenu_end_screen_ot_cur = s_gtmenu_mid_bss + 0x1ac68\n"
    "\t.globl\tg_gtmenu_cd_ring_sector_ptrs\ng_gtmenu_cd_ring_sector_ptrs = s_gtmenu_mid_bss + 0x1ac70\n"
    "\t.globl\tg_gtmenu_cd_ring_cur_dst\ng_gtmenu_cd_ring_cur_dst = s_gtmenu_mid_bss + 0x1ac74\n"
    "\t.globl\tg_gtmenu_cd_ring_slot_idx\ng_gtmenu_cd_ring_slot_idx = s_gtmenu_mid_bss + 0x1ac78\n"
    "\t.globl\tg_gtmenu_cd_ring_buffered_count\ng_gtmenu_cd_ring_buffered_count = s_gtmenu_mid_bss + 0x1ac7c\n"
    "\t.globl\tg_gtmenu_cd_ring_sectors_left\ng_gtmenu_cd_ring_sectors_left = s_gtmenu_mid_bss + 0x1ac80\n"
    "\t.globl\tg_gtmenu_carinf_file_path_buf\ng_gtmenu_carinf_file_path_buf = s_gtmenu_mid_bss + 0x1ac84\n"
    "\t.globl\tg_gtmenu_mc_open_fd\ng_gtmenu_mc_open_fd = s_gtmenu_mid_bss + 0x1ac94\n"
#else
    "\t.globl\tg_gtmenu_carinfo_dealer_offer\ng_gtmenu_carinfo_dealer_offer = s_gtmenu_mid_bss\n"
    "\t.globl\tg_gtmenu_carinfo_garage_item\ng_gtmenu_carinfo_garage_item = s_gtmenu_mid_bss + 0x18\n"
    "\t.globl\tg_gtmenu_carinfo_confirm_text\ng_gtmenu_carinfo_confirm_text = s_gtmenu_mid_bss + 0x30\n"
    "\t.globl\tg_gtmenu_carinfo_color_names\ng_gtmenu_carinfo_color_names = s_gtmenu_mid_bss + 0xb0\n"
    "\t.globl\tg_gtmenu_carinfo_car_record\ng_gtmenu_carinfo_car_record = s_gtmenu_mid_bss + 0x4b0\n"
    "\t.globl\tg_gtmenu_carinfo_racemod_flag\ng_gtmenu_carinfo_racemod_flag = s_gtmenu_mid_bss + 0x4d2\n"
    "\t.globl\tg_gtmenu_carinfo_model_rect\ng_gtmenu_carinfo_model_rect = s_gtmenu_mid_bss + 0x510\n"
    "\t.globl\tg_gtmenu_img_arc_toc_ptr\ng_gtmenu_img_arc_toc_ptr = s_gtmenu_mid_bss + 0x518\n"
    "\t.globl\tg_gtmenu_img_arc_base_lba\ng_gtmenu_img_arc_base_lba = s_gtmenu_mid_bss + 0x51c\n"
    "\t.globl\tg_gtmenu_img_name_index\ng_gtmenu_img_name_index = s_gtmenu_mid_bss + 0x520\n"
    "\t.globl\tg_gtmenu_img_arc_header\ng_gtmenu_img_arc_header = s_gtmenu_mid_bss + 0x17e8\n"
    "\t.globl\tg_gtmenu_seq_arc_base_ptr\ng_gtmenu_seq_arc_base_ptr = s_gtmenu_mid_bss + 0x17f0\n"
    "\t.globl\tg_gtmenu_seq_name_index\ng_gtmenu_seq_name_index = s_gtmenu_mid_bss + 0x17f8\n"
    "\t.globl\tg_gtmenu_widget_list\ng_gtmenu_widget_list = s_gtmenu_mid_bss + 0x1878\n"
    "\t.globl\tg_gtmenu_hovered_widget\ng_gtmenu_hovered_widget = s_gtmenu_mid_bss + 0x1880\n"
    "\t.globl\tg_gtmenu_vs_save_buf_ptr\ng_gtmenu_vs_save_buf_ptr = s_gtmenu_mid_bss + 0x1888\n"
    "\t.globl\tg_gtmenu_vs_state_ptr\ng_gtmenu_vs_state_ptr = s_gtmenu_mid_bss + 0x188c\n"
    "\t.globl\tg_gtmenu_eu_vs_screen_state\ng_gtmenu_eu_vs_screen_state = g_gtmenu_vs_state_ptr\n"
    "\t.globl\tg_gtmenu_vs_prev_handler\ng_gtmenu_vs_prev_handler = s_gtmenu_mid_bss + 0x1890\n"
    "\t.globl\tg_gtmenu_scroll_list_prev_handler\ng_gtmenu_scroll_list_prev_handler = s_gtmenu_mid_bss + 0x1894\n"
    "\t.globl\tg_gtmenu_eu_default_pulse_state\ng_gtmenu_eu_default_pulse_state = s_gtmenu_mid_bss + 0x1898\n"
    "\t.globl\tg_gtmenu_tune_car_preview_req\ng_gtmenu_tune_car_preview_req = s_gtmenu_mid_bss + 0x189c\n"
    "\t.globl\tg_gtmenu_tune_part_preview\ng_gtmenu_tune_part_preview = s_gtmenu_mid_bss + 0x18b4\n"
    "\t.globl\tg_gtmenu_tune_spec_before\ng_gtmenu_tune_spec_before = s_gtmenu_mid_bss + 0x18cc\n"
    "\t.globl\tg_gtmenu_tune_spec_after\ng_gtmenu_tune_spec_after = s_gtmenu_mid_bss + 0x1a54\n"
    "\t.globl\tg_gtmenu_tune_stats_before\ng_gtmenu_tune_stats_before = s_gtmenu_mid_bss + 0x1bdc\n"
    "\t.globl\tg_gtmenu_tune_stats_after\ng_gtmenu_tune_stats_after = s_gtmenu_mid_bss + 0x1c4c\n"
    "\t.globl\tg_gtmenu_eu_power_after_part\ng_gtmenu_eu_power_after_part = g_gtmenu_tune_stats_after\n"
    "\t.globl\tg_gtmenu_tune_selected_part_ptr\ng_gtmenu_tune_selected_part_ptr = s_gtmenu_mid_bss + 0x1cb8\n"
    "\t.globl\tg_gtmenu_ot_layer0_node\ng_gtmenu_ot_layer0_node = s_gtmenu_mid_bss + 0x1cbc\n"
    "\t.globl\tg_gtmenu_ot_layer0_ptr\ng_gtmenu_ot_layer0_ptr = s_gtmenu_mid_bss + 0x1cd4\n"
    "\t.globl\tg_gtmenu_ot_layer1_node\ng_gtmenu_ot_layer1_node = s_gtmenu_mid_bss + 0x1cd8\n"
    "\t.globl\tg_gtmenu_ot_layer1_ptr\ng_gtmenu_ot_layer1_ptr = s_gtmenu_mid_bss + 0x1cf0\n"
    "\t.globl\tg_gtmenu_ot_layer2_node\ng_gtmenu_ot_layer2_node = s_gtmenu_mid_bss + 0x1cf4\n"
    "\t.globl\tg_gtmenu_eu_overlay_ot_cur\ng_gtmenu_eu_overlay_ot_cur = s_gtmenu_mid_bss + 0x1d0c\n"
    "\t.globl\tg_gtmenu_ot_pool_cfg\ng_gtmenu_ot_pool_cfg = s_gtmenu_mid_bss + 0x1d10\n"
    "\t.globl\tg_gtmenu_ot_pool_bufs\ng_gtmenu_ot_pool_bufs = s_gtmenu_mid_bss + 0x1d14\n"
    "\t.globl\tg_gtmenu_pkt_pool_cfg\ng_gtmenu_pkt_pool_cfg = s_gtmenu_mid_bss + 0x1d1c\n"
    "\t.globl\tg_gtmenu_showroom_car_req\ng_gtmenu_showroom_car_req = s_gtmenu_mid_bss + 0x1d2c\n"
    "\t.globl\tg_gtmenu_car_file_io_buf\ng_gtmenu_car_file_io_buf = s_gtmenu_mid_bss + 0x1d44\n"
    "\t.globl\tg_gtmenu_car_model_mem_buf\ng_gtmenu_car_model_mem_buf = s_gtmenu_mid_bss + 0x5d44\n"
    "\t.globl\tg_gtmenu_car_preview_slots\ng_gtmenu_car_preview_slots = s_gtmenu_mid_bss + 0xdd44\n"
    "\t.globl\tg_gtmenu_car_preview_viewport\ng_gtmenu_car_preview_viewport = s_gtmenu_mid_bss + 0xe204\n"
    "\t.globl\tg_gtmenu_car_preview_flags\ng_gtmenu_car_preview_flags = s_gtmenu_mid_bss + 0xe20c\n"
    "\t.globl\tg_gtmenu_car_spec_prev_handler\ng_gtmenu_car_spec_prev_handler = s_gtmenu_mid_bss + 0xe214\n"
    "\t.globl\tg_gtmenu_jp_loaded_logo_name\ng_gtmenu_jp_loaded_logo_name = s_gtmenu_mid_bss + 0xe218\n"
    "\t.globl\tloadedLogoName\nloadedLogoName = g_gtmenu_jp_loaded_logo_name\n"
    "\t.globl\tg_gtmenu_jp_carinfo_prev_handler\ng_gtmenu_jp_carinfo_prev_handler = s_gtmenu_mid_bss + 0xe220\n"
    "\t.globl\tg_gtmenu_us_more_info_prev_handler\ng_gtmenu_us_more_info_prev_handler = g_gtmenu_jp_carinfo_prev_handler\n"
    "\t.globl\tg_gtmenu_jp_carinfo_page1_htm\ng_gtmenu_jp_carinfo_page1_htm = s_gtmenu_mid_bss + 0xe228\n"
    "\t.globl\tg_gtmenu_us_carinfo_page1_name\ng_gtmenu_us_carinfo_page1_name = g_gtmenu_jp_carinfo_page1_htm\n"
    "\t.globl\tg_gtmenu_jp_carinfo_page3_htm\ng_gtmenu_jp_carinfo_page3_htm = s_gtmenu_mid_bss + 0xe268\n"
    "\t.globl\tg_gtmenu_us_carinfo_page3_name\ng_gtmenu_us_carinfo_page3_name = g_gtmenu_jp_carinfo_page3_htm\n"
    "\t.globl\tg_gtmenu_confirm_prev_handler\ng_gtmenu_confirm_prev_handler = s_gtmenu_mid_bss + 0xe2a8\n"
    "\t.globl\tg_gtmenu_page_img_cache_names\ng_gtmenu_page_img_cache_names = s_gtmenu_mid_bss + 0xe2ac\n"
    "\t.globl\tg_gtmenu_page_img_cache_vram\ng_gtmenu_page_img_cache_vram = s_gtmenu_mid_bss + 0xe2ec\n"
    "\t.globl\tg_gtmenu_glyph_cache_state\ng_gtmenu_glyph_cache_state = s_gtmenu_mid_bss + 0xeb2c\n"
    "\t.globl\tg_gtmenu_glyph_vram_clear_buf\ng_gtmenu_glyph_vram_clear_buf = s_gtmenu_mid_bss + 0x10b5c\n"
    "\t.globl\tg_gtmenu_nav_rect_state\ng_gtmenu_nav_rect_state = s_gtmenu_mid_bss + 0x18b5c\n"
    "\t.globl\tg_gtmenu_nav_rect_default_buf\ng_gtmenu_nav_rect_default_buf = s_gtmenu_mid_bss + 0x18b60\n"
    "\t.globl\tg_gtmenu_html_arc_base\ng_gtmenu_html_arc_base = s_gtmenu_mid_bss + 0x18cfc\n"
    "\t.globl\tg_gtmenu_html_name_index\ng_gtmenu_html_name_index = s_gtmenu_mid_bss + 0x18d04\n"
    "\t.globl\tg_gtmenu_html_decomp_buf\ng_gtmenu_html_decomp_buf = s_gtmenu_mid_bss + 0x19fcc\n"
    "\t.globl\tg_gtmenu_frame_draw_event\ng_gtmenu_frame_draw_event = s_gtmenu_mid_bss + 0x1a3cc\n"
    "\t.globl\tg_gtmenu_pad_state_port0\ng_gtmenu_pad_state_port0 = s_gtmenu_mid_bss + 0x1a3e4\n"
    "\t.globl\tg_gtmenu_pad_state_port1\ng_gtmenu_pad_state_port1 = s_gtmenu_mid_bss + 0x1a434\n"
    "\t.globl\tg_gtmenu_back_page_name\ng_gtmenu_back_page_name = s_gtmenu_mid_bss + 0x1a484\n"
    "\t.globl\tg_gtmenu_used_sell_car_name\ng_gtmenu_used_sell_car_name = s_gtmenu_mid_bss + 0x1a4c4\n"
    "\t.globl\tg_gtmenu_carwash_prev_handler\ng_gtmenu_carwash_prev_handler = s_gtmenu_mid_bss + 0x1a544\n"
    "\t.globl\tg_gtmenu_saveload_buf_ptr\ng_gtmenu_saveload_buf_ptr = s_gtmenu_mid_bss + 0x1a548\n"
    "\t.globl\tg_gtmenu_eu_saveload_work_buf\ng_gtmenu_eu_saveload_work_buf = g_gtmenu_saveload_buf_ptr\n"
    "\t.globl\tg_gtmenu_saveload_state\ng_gtmenu_saveload_state = s_gtmenu_mid_bss + 0x1a550\n"
    "\t.globl\tg_gtmenu_saveload_cursor\ng_gtmenu_saveload_cursor = s_gtmenu_mid_bss + 0x1a552\n"
    "\t.globl\tg_gtmenu_saveload_mode\ng_gtmenu_saveload_mode = s_gtmenu_mid_bss + 0x1a554\n"
    "\t.globl\tg_gtmenu_saveload_page\ng_gtmenu_saveload_page = s_gtmenu_mid_bss + 0x1a556\n"
    "\t.globl\tg_gtmenu_saveload_slot\ng_gtmenu_saveload_slot = s_gtmenu_mid_bss + 0x1a558\n"
    "\t.globl\tg_gtmenu_saveload_mc_req\ng_gtmenu_saveload_mc_req = s_gtmenu_mid_bss + 0x1a55a\n"
    "\t.globl\tg_gtmenu_eu_saveload_mc_req\ng_gtmenu_eu_saveload_mc_req = g_gtmenu_saveload_mc_req\n"
    "\t.globl\tg_gtmenu_saveload_mc_status\ng_gtmenu_saveload_mc_status = s_gtmenu_mid_bss + 0x1a55e\n"
    "\t.globl\tg_gtmenu_saveload_opt_boxes\ng_gtmenu_saveload_opt_boxes = s_gtmenu_mid_bss + 0x1a564\n"
    "\t.globl\tg_gtmenu_saveload_opt_box1\ng_gtmenu_saveload_opt_box1 = s_gtmenu_mid_bss + 0x1a56c\n"
    "\t.globl\tg_gtmenu_saveload_ok_sfx\ng_gtmenu_saveload_ok_sfx = s_gtmenu_mid_bss + 0x1a574\n"
    "\t.globl\tg_gtmenu_saveload_cancel_sfx\ng_gtmenu_saveload_cancel_sfx = s_gtmenu_mid_bss + 0x1a576\n"
    "\t.globl\tg_gtmenu_saveload_prev_handler\ng_gtmenu_saveload_prev_handler = s_gtmenu_mid_bss + 0x1a578\n"
    "\t.globl\tg_gtmenu_eu_saveload_prev_handler\ng_gtmenu_eu_saveload_prev_handler = g_gtmenu_saveload_prev_handler\n"
    "\t.globl\tg_gtmenu_race_info_prev_handler\ng_gtmenu_race_info_prev_handler = s_gtmenu_mid_bss + 0x1a580\n"
    "\t.globl\tg_gtmenu_pad_input_event\ng_gtmenu_pad_input_event = s_gtmenu_mid_bss + 0x1a584\n"
    "\t.globl\tg_gtmenu_page_saved_font_size\ng_gtmenu_page_saved_font_size = s_gtmenu_mid_bss + 0x1a59c\n"
    "\t.globl\tg_gtmenu_spu_voice_state\ng_gtmenu_spu_voice_state = s_gtmenu_mid_bss + 0x1a5a0\n"
    "\t.globl\tg_gtmenu_spu_voice_pad_byte\ng_gtmenu_spu_voice_pad_byte = s_gtmenu_mid_bss + 0x1a5a1\n"
    "\t.globl\tg_gtmenu_spu_reverb_dirty\ng_gtmenu_spu_reverb_dirty = s_gtmenu_mid_bss + 0x1a5a2\n"
    "\t.globl\tg_gtmenu_spu_voices\ng_gtmenu_spu_voices = s_gtmenu_mid_bss + 0x1a5a8\n"
    "\t.globl\tg_gtmenu_seq_engine_state\ng_gtmenu_seq_engine_state = s_gtmenu_mid_bss + 0x1a970\n"
    "\t.globl\tg_gtmenu_seq_tick_rate\ng_gtmenu_seq_tick_rate = s_gtmenu_mid_bss + 0x1a974\n"
    "\t.globl\tg_gtmenu_end_screen_ot_slice\ng_gtmenu_end_screen_ot_slice = s_gtmenu_mid_bss + 0x1ac58\n"
    "\t.globl\tg_gtmenu_end_screen_ot_cur\ng_gtmenu_end_screen_ot_cur = s_gtmenu_mid_bss + 0x1ac68\n"
    "\t.globl\tg_gtmenu_cd_ring_sector_ptrs\ng_gtmenu_cd_ring_sector_ptrs = s_gtmenu_mid_bss + 0x1ac70\n"
    "\t.globl\tg_gtmenu_cd_ring_cur_dst\ng_gtmenu_cd_ring_cur_dst = s_gtmenu_mid_bss + 0x1ac74\n"
    "\t.globl\tg_gtmenu_cd_ring_slot_idx\ng_gtmenu_cd_ring_slot_idx = s_gtmenu_mid_bss + 0x1ac78\n"
    "\t.globl\tg_gtmenu_cd_ring_buffered_count\ng_gtmenu_cd_ring_buffered_count = s_gtmenu_mid_bss + 0x1ac7c\n"
    "\t.globl\tg_gtmenu_cd_ring_sectors_left\ng_gtmenu_cd_ring_sectors_left = s_gtmenu_mid_bss + 0x1ac80\n"
    "\t.globl\tg_gtmenu_carinf_file_path_buf\ng_gtmenu_carinf_file_path_buf = s_gtmenu_mid_bss + 0x1ac84\n"
    "\t.globl\tg_gtmenu_mc_open_fd\ng_gtmenu_mc_open_fd = s_gtmenu_mid_bss + 0x1ac94\n"
#endif
);
