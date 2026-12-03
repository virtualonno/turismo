/* GTMENU Japan low .bss globals. */
#include "bss_layout.h"
#include "spu_voice.h"
#include "sequencer.h"

BSS_ASSERT(sizeof(struct SpuVoiceState) == 968);
BSS_ASSERT(sizeof(struct GtosSequencer) == 724);

struct GtmenuJpLowBss {
    char g_gtmenu_jp_cd_root_buf[0x800];
    char g_gtmenu_car_list_primary[0x10];
    char g_gtmenu_car_list_secondary[0x10];
    char g_gtmenu_car_list_item_copy[0x18];
    unsigned char sound_vsync_node[0x10];
    int bgm_current;
    unsigned char bgm_volume[0x2];
    unsigned char se_volume[0x2];
    unsigned char g_gtmenu_sfx_voice_desc[0x10];
    char bgm_seq[0x2a8];
    char inst_bank_buf[0x2800];
    int inst_bank;
    unsigned char bss_padding_1[0x4];
    int g_gtmenu_car_db_ptr;
    int g_gtmenu_used_car_lot_ptr;
    char g_gtmenu_trade_input_delay[0x2];
    short g_gtmenu_trade_selected_opt;
    unsigned char g_gtmenu_trade_page_state[0x2];
    char g_gtmenu_trade_mc_req[0x6];
    char g_gtmenu_trade_opt_boxes[0x8];
    char g_gtmenu_trade_opt_box_second[0x4];
    unsigned char g_gtmenu_trade_selected_car[0x48];
    char g_gtmenu_trade_price_info[0x10];
    int g_gtmenu_trade_save_buf_ptr;
    unsigned char bss_padding_2[0x4];
    int g_gtmenu_trade_list_rect_lo;
    int g_gtmenu_trade_list_rect_hi;
    int g_gtmenu_trade_prev_handler;
    unsigned char bss_padding_3[0x4];
    char g_gtmenu_jp_part_label_buf[0x80];
    unsigned char g_gtmenu_carinfo_dealer_offer[0x18];
    unsigned char g_gtmenu_carinfo_garage_item[0x18];
    char g_gtmenu_carinfo_confirm_text[0x80];
    char g_gtmenu_carinfo_color_names[0x400];
    char g_gtmenu_carinfo_car_record[0x22];
    unsigned short g_gtmenu_carinfo_racemod_flag;
    unsigned char bss_padding_4[0x3c];
    unsigned char g_gtmenu_carinfo_model_rect[0x8];
    int g_gtmenu_img_arc_toc_ptr;
    int g_gtmenu_img_arc_base_lba;
    unsigned char g_gtmenu_img_name_index[0x12c8];
    int g_gtmenu_seq_arc_base_ptr;
    unsigned char bss_padding_5[0x4];
    unsigned char g_gtmenu_seq_name_index[0x80];
    unsigned char g_gtmenu_widget_list[0x8];
    int g_gtmenu_hovered_widget;
    unsigned char bss_padding_6[0x4];
    void *g_gtmenu_vs_save_buf_ptr;
    int g_gtmenu_vs_state_ptr;
    int g_gtmenu_vs_prev_handler;
    int g_gtmenu_scroll_list_prev_handler;
    char g_gtmenu_default_pulse_state[0x4];
    int g_gtmenu_saveload_buf_ptr;
    unsigned char bss_padding_7[0x4];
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
    unsigned char bss_padding_8[0x4];
    unsigned char g_gtmenu_tune_car_preview_req[0x18];
    unsigned char g_gtmenu_tune_part_preview[0x18];
    char g_gtmenu_tune_spec_before[0x188];
    char g_gtmenu_tune_spec_after[0x188];
    char g_gtmenu_tune_stats_before[0x70];
    int g_gtmenu_tune_stats_after;
    unsigned char bss_padding_9[0x68];
    void *g_gtmenu_tune_selected_part_ptr;
    char g_gtmenu_ot_layer0_node[0x18];
    int g_gtmenu_ot_layer0_ptr;
    char g_gtmenu_ot_layer1_node[0x18];
    int g_gtmenu_ot_layer1_ptr;
    char g_gtmenu_ot_layer2_node[0x18];
    int g_gtmenu_ot_layer2_ptr;
    unsigned char g_gtmenu_ot_pool_cfg[0x4];
    unsigned char g_gtmenu_ot_pool_bufs[0x8];
    unsigned char g_gtmenu_pkt_pool_cfg[0x10];
    unsigned char g_gtmenu_showroom_car_req[0x18];
    char g_gtmenu_car_file_io_buf[0x4000];
    char g_gtmenu_car_model_mem_buf[0x8000];
    unsigned char g_gtmenu_car_preview_slots[0x4c0];
    unsigned char g_gtmenu_car_preview_viewport[0x8];
    int g_gtmenu_car_preview_flags;
    unsigned char bss_padding_10[0x4];
    char g_gtmenu_jp_loaded_logo_name[0x8];
    int g_gtmenu_jp_carinfo_prev_handler;
    unsigned char bss_padding_11[0x4];
    char g_gtmenu_jp_carinfo_page1_htm[0x40];
    char g_gtmenu_jp_carinfo_page2_htm[0x40];
    char g_gtmenu_jp_carinfo_page3_htm[0x40];
    int g_gtmenu_car_spec_prev_handler;
    unsigned char g_gtmenu_confirm_prev_handler[0x4];
    char g_gtmenu_page_img_cache_names[0x40];
    int g_gtmenu_page_img_cache_vram;
    unsigned char bss_padding_12[0x83c];
    char g_gtmenu_glyph_cache_state[0x2030];
    char g_gtmenu_glyph_vram_clear_buf[0x8000];
    int g_gtmenu_nav_rect_state;
    char g_gtmenu_nav_rect_default_buf[0x19c];
    int g_gtmenu_html_arc_base;
    unsigned char bss_padding_13[0x4];
    unsigned char g_gtmenu_html_name_index[0x12c8];
    char g_gtmenu_html_decomp_buf[0x400];
    unsigned char g_gtmenu_frame_draw_event[0x18];
    char g_gtmenu_pad_state_port0[0x50];
    char g_gtmenu_pad_state_port1[0x50];
    char g_gtmenu_back_page_name[0x40];
    char g_gtmenu_used_sell_car_name[0x80];
    int g_gtmenu_carwash_prev_handler;
    int g_gtmenu_race_info_prev_handler;
    unsigned char g_gtmenu_pad_input_event[0x18];
    unsigned char g_gtmenu_page_saved_font_size[0x4];
    struct { struct SpuVoiceState state; unsigned char tail_gap[8]; } spu_voice_mgr;
    struct { struct GtosSequencer state; unsigned char tail_gap[12]; } sequencer;
    unsigned char bss_padding_14[0x8];
    unsigned char g_gtmenu_end_screen_ot_slice[0x10];
    int g_gtmenu_end_screen_ot_cur;
    unsigned char bss_padding_15[0x4];
    char g_gtmenu_carinf_file_path_buf[0x10];
    void *g_gtmenu_cd_ring_sector_ptrs;
    int g_gtmenu_cd_ring_cur_dst;
    int g_gtmenu_cd_ring_slot_idx;
    int g_gtmenu_cd_ring_buffered_count;
    int g_gtmenu_cd_ring_sectors_left;
    int g_gtmenu_mc_open_fd;
};
BSS_ASSERT(sizeof(struct GtmenuJpLowBss) == 0x1e0f0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpLowBss, g_gtmenu_jp_cd_root_buf) == 0x0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpLowBss, inst_bank_buf) == 0xb08);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpLowBss, g_gtmenu_img_name_index) == 0x3940);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpLowBss, g_gtmenu_car_file_io_buf) == 0x5194);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpLowBss, g_gtmenu_car_model_mem_buf) == 0x9194);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpLowBss, g_gtmenu_glyph_cache_state) == 0x11fbc);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpLowBss, g_gtmenu_glyph_vram_clear_buf) == 0x13fec);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpLowBss, g_gtmenu_html_name_index) == 0x1c194);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpLowBss, spu_voice_mgr) == 0x1d9f8);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpLowBss, sequencer) == 0x1ddc8);

static struct GtmenuJpLowBss s_gtmenu_jp_bss;

asm(
    "\t.globl\tg_gtmenu_jp_cd_root_buf\ng_gtmenu_jp_cd_root_buf = s_gtmenu_jp_bss\n"
    "\t.globl\tg_gtmenu_car_list_primary\ng_gtmenu_car_list_primary = s_gtmenu_jp_bss + 0x800\n"
    "\t.globl\tg_gtmenu_car_list_secondary\ng_gtmenu_car_list_secondary = s_gtmenu_jp_bss + 0x810\n"
    "\t.globl\tg_gtmenu_car_list_item_copy\ng_gtmenu_car_list_item_copy = s_gtmenu_jp_bss + 0x820\n"
    "\t.globl\tsound_vsync_node\nsound_vsync_node = s_gtmenu_jp_bss + 0x838\n"
    "\t.globl\tbgm_current\nbgm_current = s_gtmenu_jp_bss + 0x848\n"
    "\t.globl\tbgm_volume\nbgm_volume = s_gtmenu_jp_bss + 0x84c\n"
    "\t.globl\tse_volume\nse_volume = s_gtmenu_jp_bss + 0x84e\n"
    "\t.globl\tg_gtmenu_sfx_voice_desc\ng_gtmenu_sfx_voice_desc = s_gtmenu_jp_bss + 0x850\n"
    "\t.globl\tbgm_seq\nbgm_seq = s_gtmenu_jp_bss + 0x860\n"
    "\t.globl\tinst_bank_buf\ninst_bank_buf = s_gtmenu_jp_bss + 0xb08\n"
    "\t.globl\tinst_bank\ninst_bank = s_gtmenu_jp_bss + 0x3308\n"
    "\t.globl\tg_gtmenu_car_db_ptr\ng_gtmenu_car_db_ptr = s_gtmenu_jp_bss + 0x3310\n"
    "\t.globl\tg_gtmenu_used_car_lot_ptr\ng_gtmenu_used_car_lot_ptr = s_gtmenu_jp_bss + 0x3314\n"
    "\t.globl\tg_gtmenu_trade_input_delay\ng_gtmenu_trade_input_delay = s_gtmenu_jp_bss + 0x3318\n"
    "\t.globl\tg_gtmenu_trade_selected_opt\ng_gtmenu_trade_selected_opt = s_gtmenu_jp_bss + 0x331a\n"
    "\t.globl\tg_gtmenu_trade_page_state\ng_gtmenu_trade_page_state = s_gtmenu_jp_bss + 0x331c\n"
    "\t.globl\tg_gtmenu_trade_mc_req\ng_gtmenu_trade_mc_req = s_gtmenu_jp_bss + 0x331e\n"
    "\t.globl\tg_gtmenu_trade_opt_boxes\ng_gtmenu_trade_opt_boxes = s_gtmenu_jp_bss + 0x3324\n"
    "\t.globl\tg_gtmenu_trade_opt_box1\ng_gtmenu_trade_opt_box1 = s_gtmenu_jp_bss + 0x332c\n"
    "\t.globl\tg_gtmenu_trade_selected_car\ng_gtmenu_trade_selected_car = s_gtmenu_jp_bss + 0x3330\n"
    "\t.globl\tg_gtmenu_trade_price_info\ng_gtmenu_trade_price_info = s_gtmenu_jp_bss + 0x3378\n"
    "\t.globl\tg_gtmenu_trade_save_buf_ptr\ng_gtmenu_trade_save_buf_ptr = s_gtmenu_jp_bss + 0x3388\n"
    "\t.globl\tg_gtmenu_trade_list_rect_lo\ng_gtmenu_trade_list_rect_lo = s_gtmenu_jp_bss + 0x3390\n"
    "\t.globl\tg_gtmenu_trade_list_rect_hi\ng_gtmenu_trade_list_rect_hi = s_gtmenu_jp_bss + 0x3394\n"
    "\t.globl\tg_gtmenu_trade_prev_handler\ng_gtmenu_trade_prev_handler = s_gtmenu_jp_bss + 0x3398\n"
    "\t.globl\tg_gtmenu_jp_part_label_buf\ng_gtmenu_jp_part_label_buf = s_gtmenu_jp_bss + 0x33a0\n"
    "\t.globl\tg_gtmenu_carinfo_dealer_offer\ng_gtmenu_carinfo_dealer_offer = s_gtmenu_jp_bss + 0x3420\n"
    "\t.globl\tg_gtmenu_carinfo_garage_item\ng_gtmenu_carinfo_garage_item = s_gtmenu_jp_bss + 0x3438\n"
    "\t.globl\tg_gtmenu_carinfo_confirm_text\ng_gtmenu_carinfo_confirm_text = s_gtmenu_jp_bss + 0x3450\n"
    "\t.globl\tg_gtmenu_carinfo_color_names\ng_gtmenu_carinfo_color_names = s_gtmenu_jp_bss + 0x34d0\n"
    "\t.globl\tg_gtmenu_carinfo_car_record\ng_gtmenu_carinfo_car_record = s_gtmenu_jp_bss + 0x38d0\n"
    "\t.globl\tg_gtmenu_carinfo_racemod_flag\ng_gtmenu_carinfo_racemod_flag = s_gtmenu_jp_bss + 0x38f2\n"
    "\t.globl\tg_gtmenu_carinfo_model_rect\ng_gtmenu_carinfo_model_rect = s_gtmenu_jp_bss + 0x3930\n"
    "\t.globl\tg_gtmenu_img_arc_toc_ptr\ng_gtmenu_img_arc_toc_ptr = s_gtmenu_jp_bss + 0x3938\n"
    "\t.globl\tg_gtmenu_img_arc_base_lba\ng_gtmenu_img_arc_base_lba = s_gtmenu_jp_bss + 0x393c\n"
    "\t.globl\tg_gtmenu_img_name_index\ng_gtmenu_img_name_index = s_gtmenu_jp_bss + 0x3940\n"
    "\t.globl\tg_gtmenu_seq_arc_base_ptr\ng_gtmenu_seq_arc_base_ptr = s_gtmenu_jp_bss + 0x4c08\n"
    "\t.globl\tg_gtmenu_seq_name_index\ng_gtmenu_seq_name_index = s_gtmenu_jp_bss + 0x4c10\n"
    "\t.globl\tg_gtmenu_widget_list\ng_gtmenu_widget_list = s_gtmenu_jp_bss + 0x4c90\n"
    "\t.globl\tg_gtmenu_hovered_widget\ng_gtmenu_hovered_widget = s_gtmenu_jp_bss + 0x4c98\n"
    "\t.globl\tg_gtmenu_vs_save_buf_ptr\ng_gtmenu_vs_save_buf_ptr = s_gtmenu_jp_bss + 0x4ca0\n"
    "\t.globl\tg_gtmenu_vs_state_ptr\ng_gtmenu_vs_state_ptr = s_gtmenu_jp_bss + 0x4ca4\n"
    "\t.globl\tg_gtmenu_vs_prev_handler\ng_gtmenu_vs_prev_handler = s_gtmenu_jp_bss + 0x4ca8\n"
    "\t.globl\tg_gtmenu_scroll_list_prev_handler\ng_gtmenu_scroll_list_prev_handler = s_gtmenu_jp_bss + 0x4cac\n"
    "\t.globl\tg_gtmenu_default_pulse_state\ng_gtmenu_default_pulse_state = s_gtmenu_jp_bss + 0x4cb0\n"
    "\t.globl\tg_gtmenu_saveload_buf_ptr\ng_gtmenu_saveload_buf_ptr = s_gtmenu_jp_bss + 0x4cb4\n"
    "\t.globl\tg_gtmenu_eu_saveload_work_buf\ng_gtmenu_eu_saveload_work_buf = g_gtmenu_saveload_buf_ptr\n"
    "\t.globl\tg_gtmenu_saveload_state\ng_gtmenu_saveload_state = s_gtmenu_jp_bss + 0x4cbc\n"
    "\t.globl\tg_gtmenu_saveload_cursor\ng_gtmenu_saveload_cursor = s_gtmenu_jp_bss + 0x4cbe\n"
    "\t.globl\tg_gtmenu_saveload_mode\ng_gtmenu_saveload_mode = s_gtmenu_jp_bss + 0x4cc0\n"
    "\t.globl\tg_gtmenu_saveload_page\ng_gtmenu_saveload_page = s_gtmenu_jp_bss + 0x4cc2\n"
    "\t.globl\tg_gtmenu_saveload_slot\ng_gtmenu_saveload_slot = s_gtmenu_jp_bss + 0x4cc4\n"
    "\t.globl\tg_gtmenu_saveload_mc_req\ng_gtmenu_saveload_mc_req = s_gtmenu_jp_bss + 0x4cc6\n"
    "\t.globl\tg_gtmenu_eu_saveload_mc_req\ng_gtmenu_eu_saveload_mc_req = g_gtmenu_saveload_mc_req\n"
    "\t.globl\tg_gtmenu_saveload_mc_status\ng_gtmenu_saveload_mc_status = s_gtmenu_jp_bss + 0x4cca\n"
    "\t.globl\tg_gtmenu_saveload_opt_boxes\ng_gtmenu_saveload_opt_boxes = s_gtmenu_jp_bss + 0x4cd0\n"
    "\t.globl\tg_gtmenu_saveload_opt_box1\ng_gtmenu_saveload_opt_box1 = s_gtmenu_jp_bss + 0x4cd8\n"
    "\t.globl\tg_gtmenu_saveload_ok_sfx\ng_gtmenu_saveload_ok_sfx = s_gtmenu_jp_bss + 0x4ce0\n"
    "\t.globl\tg_gtmenu_saveload_cancel_sfx\ng_gtmenu_saveload_cancel_sfx = s_gtmenu_jp_bss + 0x4ce2\n"
    "\t.globl\tg_gtmenu_saveload_prev_handler\ng_gtmenu_saveload_prev_handler = s_gtmenu_jp_bss + 0x4ce4\n"
    "\t.globl\tg_gtmenu_eu_saveload_prev_handler\ng_gtmenu_eu_saveload_prev_handler = g_gtmenu_saveload_prev_handler\n"
    "\t.globl\tg_gtmenu_tune_car_preview_req\ng_gtmenu_tune_car_preview_req = s_gtmenu_jp_bss + 0x4cec\n"
    "\t.globl\tg_gtmenu_tune_part_preview\ng_gtmenu_tune_part_preview = s_gtmenu_jp_bss + 0x4d04\n"
    "\t.globl\tg_gtmenu_tune_spec_before\ng_gtmenu_tune_spec_before = s_gtmenu_jp_bss + 0x4d1c\n"
    "\t.globl\tg_gtmenu_tune_spec_after\ng_gtmenu_tune_spec_after = s_gtmenu_jp_bss + 0x4ea4\n"
    "\t.globl\tg_gtmenu_tune_stats_before\ng_gtmenu_tune_stats_before = s_gtmenu_jp_bss + 0x502c\n"
    "\t.globl\tg_gtmenu_tune_stats_after\ng_gtmenu_tune_stats_after = s_gtmenu_jp_bss + 0x509c\n"
    "\t.globl\tg_gtmenu_tune_selected_part_ptr\ng_gtmenu_tune_selected_part_ptr = s_gtmenu_jp_bss + 0x5108\n"
    "\t.globl\tg_gtmenu_ot_layer0_node\ng_gtmenu_ot_layer0_node = s_gtmenu_jp_bss + 0x510c\n"
    "\t.globl\tg_gtmenu_ot_layer0_ptr\ng_gtmenu_ot_layer0_ptr = s_gtmenu_jp_bss + 0x5124\n"
    "\t.globl\tg_gtmenu_ot_layer1_node\ng_gtmenu_ot_layer1_node = s_gtmenu_jp_bss + 0x5128\n"
    "\t.globl\tg_gtmenu_ot_layer1_ptr\ng_gtmenu_ot_layer1_ptr = s_gtmenu_jp_bss + 0x5140\n"
    "\t.globl\tg_gtmenu_ot_layer2_node\ng_gtmenu_ot_layer2_node = s_gtmenu_jp_bss + 0x5144\n"
    "\t.globl\tg_gtmenu_ot_layer2_ptr\ng_gtmenu_ot_layer2_ptr = s_gtmenu_jp_bss + 0x515c\n"
    "\t.globl\tg_gtmenu_ot_pool_cfg\ng_gtmenu_ot_pool_cfg = s_gtmenu_jp_bss + 0x5160\n"
    "\t.globl\tg_gtmenu_ot_pool_bufs\ng_gtmenu_ot_pool_bufs = s_gtmenu_jp_bss + 0x5164\n"
    "\t.globl\tg_gtmenu_pkt_pool_cfg\ng_gtmenu_pkt_pool_cfg = s_gtmenu_jp_bss + 0x516c\n"
    "\t.globl\tg_gtmenu_showroom_car_req\ng_gtmenu_showroom_car_req = s_gtmenu_jp_bss + 0x517c\n"
    "\t.globl\tg_gtmenu_car_file_io_buf\ng_gtmenu_car_file_io_buf = s_gtmenu_jp_bss + 0x5194\n"
    "\t.globl\tg_gtmenu_car_model_mem_buf\ng_gtmenu_car_model_mem_buf = s_gtmenu_jp_bss + 0x9194\n"
    "\t.globl\tg_gtmenu_car_preview_slots\ng_gtmenu_car_preview_slots = s_gtmenu_jp_bss + 0x11194\n"
    "\t.globl\tg_gtmenu_car_preview_viewport\ng_gtmenu_car_preview_viewport = s_gtmenu_jp_bss + 0x11654\n"
    "\t.globl\tg_gtmenu_car_preview_flags\ng_gtmenu_car_preview_flags = s_gtmenu_jp_bss + 0x1165c\n"
    "\t.globl\tg_gtmenu_jp_loaded_logo_name\ng_gtmenu_jp_loaded_logo_name = s_gtmenu_jp_bss + 0x11664\n"
    "\t.globl\tg_gtmenu_jp_carinfo_prev_handler\ng_gtmenu_jp_carinfo_prev_handler = s_gtmenu_jp_bss + 0x1166c\n"
    "\t.globl\tg_gtmenu_jp_carinfo_page1_htm\ng_gtmenu_jp_carinfo_page1_htm = s_gtmenu_jp_bss + 0x11674\n"
    "\t.globl\tg_gtmenu_jp_carinfo_page2_htm\ng_gtmenu_jp_carinfo_page2_htm = s_gtmenu_jp_bss + 0x116b4\n"
    "\t.globl\tg_gtmenu_jp_carinfo_page3_htm\ng_gtmenu_jp_carinfo_page3_htm = s_gtmenu_jp_bss + 0x116f4\n"
    "\t.globl\tg_gtmenu_car_spec_prev_handler\ng_gtmenu_car_spec_prev_handler = s_gtmenu_jp_bss + 0x11734\n"
    "\t.globl\tg_gtmenu_confirm_prev_handler\ng_gtmenu_confirm_prev_handler = s_gtmenu_jp_bss + 0x11738\n"
    "\t.globl\tg_gtmenu_page_img_cache_names\ng_gtmenu_page_img_cache_names = s_gtmenu_jp_bss + 0x1173c\n"
    "\t.globl\tg_gtmenu_page_img_cache_vram\ng_gtmenu_page_img_cache_vram = s_gtmenu_jp_bss + 0x1177c\n"
    "\t.globl\tg_gtmenu_glyph_cache_state\ng_gtmenu_glyph_cache_state = s_gtmenu_jp_bss + 0x11fbc\n"
    "\t.globl\tg_gtmenu_glyph_vram_clear_buf\ng_gtmenu_glyph_vram_clear_buf = s_gtmenu_jp_bss + 0x13fec\n"
    "\t.globl\tg_gtmenu_nav_rect_state\ng_gtmenu_nav_rect_state = s_gtmenu_jp_bss + 0x1bfec\n"
    "\t.globl\tg_gtmenu_nav_rect_default_buf\ng_gtmenu_nav_rect_default_buf = s_gtmenu_jp_bss + 0x1bff0\n"
    "\t.globl\tg_gtmenu_html_arc_base\ng_gtmenu_html_arc_base = s_gtmenu_jp_bss + 0x1c18c\n"
    "\t.globl\tg_gtmenu_html_name_index\ng_gtmenu_html_name_index = s_gtmenu_jp_bss + 0x1c194\n"
    "\t.globl\tg_gtmenu_html_decomp_buf\ng_gtmenu_html_decomp_buf = s_gtmenu_jp_bss + 0x1d45c\n"
    "\t.globl\tg_gtmenu_frame_draw_event\ng_gtmenu_frame_draw_event = s_gtmenu_jp_bss + 0x1d85c\n"
    "\t.globl\tg_gtmenu_pad_state_port0\ng_gtmenu_pad_state_port0 = s_gtmenu_jp_bss + 0x1d874\n"
    "\t.globl\tg_gtmenu_pad_state_port1\ng_gtmenu_pad_state_port1 = s_gtmenu_jp_bss + 0x1d8c4\n"
    "\t.globl\tg_gtmenu_back_page_name\ng_gtmenu_back_page_name = s_gtmenu_jp_bss + 0x1d914\n"
    "\t.globl\tg_gtmenu_used_sell_car_name\ng_gtmenu_used_sell_car_name = s_gtmenu_jp_bss + 0x1d954\n"
    "\t.globl\tg_gtmenu_carwash_prev_handler\ng_gtmenu_carwash_prev_handler = s_gtmenu_jp_bss + 0x1d9d4\n"
    "\t.globl\tg_gtmenu_race_info_prev_handler\ng_gtmenu_race_info_prev_handler = s_gtmenu_jp_bss + 0x1d9d8\n"
    "\t.globl\tg_gtmenu_pad_input_event\ng_gtmenu_pad_input_event = s_gtmenu_jp_bss + 0x1d9dc\n"
    "\t.globl\tg_gtmenu_page_saved_font_size\ng_gtmenu_page_saved_font_size = s_gtmenu_jp_bss + 0x1d9f4\n"
    "\t.globl\tg_gtmenu_spu_voice_state\ng_gtmenu_spu_voice_state = s_gtmenu_jp_bss + 0x1d9f8\n"
    "\t.globl\tg_gtmenu_spu_voice_pad_byte\ng_gtmenu_spu_voice_pad_byte = s_gtmenu_jp_bss + 0x1d9f9\n"
    "\t.globl\tg_gtmenu_spu_reverb_dirty\ng_gtmenu_spu_reverb_dirty = s_gtmenu_jp_bss + 0x1d9fa\n"
    "\t.globl\tg_gtmenu_spu_voices\ng_gtmenu_spu_voices = s_gtmenu_jp_bss + 0x1da00\n"
    "\t.globl\tg_gtmenu_seq_engine_state\ng_gtmenu_seq_engine_state = s_gtmenu_jp_bss + 0x1ddc8\n"
    "\t.globl\tg_gtmenu_seq_tick_rate\ng_gtmenu_seq_tick_rate = s_gtmenu_jp_bss + 0x1ddcc\n"
    "\t.globl\tg_gtmenu_end_screen_ot_slice\ng_gtmenu_end_screen_ot_slice = s_gtmenu_jp_bss + 0x1e0b0\n"
    "\t.globl\tg_gtmenu_end_screen_ot_cur\ng_gtmenu_end_screen_ot_cur = s_gtmenu_jp_bss + 0x1e0c0\n"
    "\t.globl\tg_gtmenu_carinf_file_path_buf\ng_gtmenu_carinf_file_path_buf = s_gtmenu_jp_bss + 0x1e0c8\n"
    "\t.globl\tg_gtmenu_cd_ring_sector_ptrs\ng_gtmenu_cd_ring_sector_ptrs = s_gtmenu_jp_bss + 0x1e0d8\n"
    "\t.globl\tg_gtmenu_cd_ring_cur_dst\ng_gtmenu_cd_ring_cur_dst = s_gtmenu_jp_bss + 0x1e0dc\n"
    "\t.globl\tg_gtmenu_cd_ring_slot_idx\ng_gtmenu_cd_ring_slot_idx = s_gtmenu_jp_bss + 0x1e0e0\n"
    "\t.globl\tg_gtmenu_cd_ring_buffered_count\ng_gtmenu_cd_ring_buffered_count = s_gtmenu_jp_bss + 0x1e0e4\n"
    "\t.globl\tg_gtmenu_cd_ring_sectors_left\ng_gtmenu_cd_ring_sectors_left = s_gtmenu_jp_bss + 0x1e0e8\n"
    "\t.globl\tg_gtmenu_mc_open_fd\ng_gtmenu_mc_open_fd = s_gtmenu_jp_bss + 0x1e0ec\n"
);
