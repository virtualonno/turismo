/* Western middle .bss globals. */
#include "bss_layout.h"
#include "spu_voice.h"
#include "sequencer.h"

BSS_ASSERT(sizeof(struct SpuVoiceState) == 968);
BSS_ASSERT(sizeof(struct GtosSequencer) == 724);

struct GtmenuMidBssWest {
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
};
BSS_ASSERT(sizeof(struct GtmenuMidBssWest) == 0x193c8);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuMidBssWest, g_gtmenu_car_file_io_buf) == 0x4bc);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuMidBssWest, g_gtmenu_car_model_mem_buf) == 0x44bc);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuMidBssWest, g_gtmenu_glyph_cache_state) == 0xd2a4);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuMidBssWest, g_gtmenu_glyph_vram_clear_buf) == 0xf2d4);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuMidBssWest, g_gtmenu_html_name_index) == 0x1747c);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuMidBssWest, spu_voice_mgr) == 0x18d18);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuMidBssWest, sequencer) == 0x190e8);

static struct GtmenuMidBssWest s_gtmenu_mid_bss;

asm(
#ifdef VERSION_US
    "\t.globl\tg_gtmenu_vs_save_buf_ptr\ng_gtmenu_vs_save_buf_ptr = s_gtmenu_mid_bss\n"
    "\t.globl\tg_gtmenu_vs_state_ptr\ng_gtmenu_vs_state_ptr = s_gtmenu_mid_bss + 0x4\n"
    "\t.globl\tg_gtmenu_us_vs_screen_state\ng_gtmenu_us_vs_screen_state = g_gtmenu_vs_state_ptr\n"
    "\t.globl\tg_gtmenu_vs_prev_handler\ng_gtmenu_vs_prev_handler = s_gtmenu_mid_bss + 0x8\n"
    "\t.globl\tg_gtmenu_us_vs_prev_handler\ng_gtmenu_us_vs_prev_handler = g_gtmenu_vs_prev_handler\n"
    "\t.globl\tg_gtmenu_scroll_list_prev_handler\ng_gtmenu_scroll_list_prev_handler = s_gtmenu_mid_bss + 0xc\n"
    "\t.globl\tg_gtmenu_us_default_pulse_state\ng_gtmenu_us_default_pulse_state = s_gtmenu_mid_bss + 0x10\n"
    "\t.globl\tg_gtmenu_tune_car_preview_req\ng_gtmenu_tune_car_preview_req = s_gtmenu_mid_bss + 0x14\n"
    "\t.globl\tg_gtmenu_tune_part_preview\ng_gtmenu_tune_part_preview = s_gtmenu_mid_bss + 0x2c\n"
    "\t.globl\tg_gtmenu_tune_spec_before\ng_gtmenu_tune_spec_before = s_gtmenu_mid_bss + 0x44\n"
    "\t.globl\tg_gtmenu_tune_spec_after\ng_gtmenu_tune_spec_after = s_gtmenu_mid_bss + 0x1cc\n"
    "\t.globl\tg_gtmenu_tune_stats_before\ng_gtmenu_tune_stats_before = s_gtmenu_mid_bss + 0x354\n"
    "\t.globl\tg_gtmenu_us_power_before_part\ng_gtmenu_us_power_before_part = g_gtmenu_tune_stats_before\n"
    "\t.globl\tg_gtmenu_tune_stats_after\ng_gtmenu_tune_stats_after = s_gtmenu_mid_bss + 0x3c4\n"
    "\t.globl\tg_gtmenu_us_power_after_part\ng_gtmenu_us_power_after_part = g_gtmenu_tune_stats_after\n"
    "\t.globl\tg_gtmenu_tune_selected_part_ptr\ng_gtmenu_tune_selected_part_ptr = s_gtmenu_mid_bss + 0x430\n"
    "\t.globl\tg_gtmenu_ot_layer0_node\ng_gtmenu_ot_layer0_node = s_gtmenu_mid_bss + 0x434\n"
    "\t.globl\tg_gtmenu_ot_layer0_ptr\ng_gtmenu_ot_layer0_ptr = s_gtmenu_mid_bss + 0x44c\n"
    "\t.globl\tg_gtmenu_ot_layer1_node\ng_gtmenu_ot_layer1_node = s_gtmenu_mid_bss + 0x450\n"
    "\t.globl\tg_gtmenu_ot_layer1_ptr\ng_gtmenu_ot_layer1_ptr = s_gtmenu_mid_bss + 0x468\n"
    "\t.globl\tg_gtmenu_ot_layer2_node\ng_gtmenu_ot_layer2_node = s_gtmenu_mid_bss + 0x46c\n"
    "\t.globl\tg_gtmenu_us_overlay_ot_cur\ng_gtmenu_us_overlay_ot_cur = s_gtmenu_mid_bss + 0x484\n"
    "\t.globl\tg_gtmenu_ot_pool_cfg\ng_gtmenu_ot_pool_cfg = s_gtmenu_mid_bss + 0x488\n"
    "\t.globl\tg_gtmenu_ot_pool_bufs\ng_gtmenu_ot_pool_bufs = s_gtmenu_mid_bss + 0x48c\n"
    "\t.globl\tg_gtmenu_pkt_pool_cfg\ng_gtmenu_pkt_pool_cfg = s_gtmenu_mid_bss + 0x494\n"
    "\t.globl\tg_gtmenu_showroom_car_req\ng_gtmenu_showroom_car_req = s_gtmenu_mid_bss + 0x4a4\n"
    "\t.globl\tg_gtmenu_car_file_io_buf\ng_gtmenu_car_file_io_buf = s_gtmenu_mid_bss + 0x4bc\n"
    "\t.globl\tg_gtmenu_car_model_mem_buf\ng_gtmenu_car_model_mem_buf = s_gtmenu_mid_bss + 0x44bc\n"
    "\t.globl\tg_gtmenu_car_preview_slots\ng_gtmenu_car_preview_slots = s_gtmenu_mid_bss + 0xc4bc\n"
    "\t.globl\tg_gtmenu_car_preview_viewport\ng_gtmenu_car_preview_viewport = s_gtmenu_mid_bss + 0xc97c\n"
    "\t.globl\tg_gtmenu_car_preview_flags\ng_gtmenu_car_preview_flags = s_gtmenu_mid_bss + 0xc984\n"
    "\t.globl\tg_gtmenu_car_spec_prev_handler\ng_gtmenu_car_spec_prev_handler = s_gtmenu_mid_bss + 0xc98c\n"
    "\t.globl\tg_gtmenu_jp_loaded_logo_name\ng_gtmenu_jp_loaded_logo_name = s_gtmenu_mid_bss + 0xc990\n"
    "\t.globl\tg_gtmenu_us_loaded_logo_name\ng_gtmenu_us_loaded_logo_name = g_gtmenu_jp_loaded_logo_name\n"
    "\t.globl\tg_gtmenu_jp_carinfo_prev_handler\ng_gtmenu_jp_carinfo_prev_handler = s_gtmenu_mid_bss + 0xc998\n"
    "\t.globl\tg_gtmenu_us_more_info_prev_handler\ng_gtmenu_us_more_info_prev_handler = g_gtmenu_jp_carinfo_prev_handler\n"
    "\t.globl\tg_gtmenu_jp_carinfo_page1_htm\ng_gtmenu_jp_carinfo_page1_htm = s_gtmenu_mid_bss + 0xc9a0\n"
    "\t.globl\tg_gtmenu_us_carinfo_page1_name\ng_gtmenu_us_carinfo_page1_name = g_gtmenu_jp_carinfo_page1_htm\n"
    "\t.globl\tg_gtmenu_jp_carinfo_page3_htm\ng_gtmenu_jp_carinfo_page3_htm = s_gtmenu_mid_bss + 0xc9e0\n"
    "\t.globl\tg_gtmenu_us_carinfo_page3_name\ng_gtmenu_us_carinfo_page3_name = g_gtmenu_jp_carinfo_page3_htm\n"
    "\t.globl\tg_gtmenu_confirm_prev_handler\ng_gtmenu_confirm_prev_handler = s_gtmenu_mid_bss + 0xca20\n"
    "\t.globl\tg_gtmenu_page_img_cache_names\ng_gtmenu_page_img_cache_names = s_gtmenu_mid_bss + 0xca24\n"
    "\t.globl\tg_gtmenu_page_img_cache_vram\ng_gtmenu_page_img_cache_vram = s_gtmenu_mid_bss + 0xca64\n"
    "\t.globl\tg_gtmenu_glyph_cache_state\ng_gtmenu_glyph_cache_state = s_gtmenu_mid_bss + 0xd2a4\n"
    "\t.globl\tg_gtmenu_glyph_vram_clear_buf\ng_gtmenu_glyph_vram_clear_buf = s_gtmenu_mid_bss + 0xf2d4\n"
    "\t.globl\tg_gtmenu_nav_rect_state\ng_gtmenu_nav_rect_state = s_gtmenu_mid_bss + 0x172d4\n"
    "\t.globl\tg_gtmenu_nav_rect_default_buf\ng_gtmenu_nav_rect_default_buf = s_gtmenu_mid_bss + 0x172d8\n"
    "\t.globl\tg_gtmenu_html_arc_base\ng_gtmenu_html_arc_base = s_gtmenu_mid_bss + 0x17474\n"
    "\t.globl\tg_gtmenu_html_name_index\ng_gtmenu_html_name_index = s_gtmenu_mid_bss + 0x1747c\n"
    "\t.globl\tg_gtmenu_html_decomp_buf\ng_gtmenu_html_decomp_buf = s_gtmenu_mid_bss + 0x18744\n"
    "\t.globl\tg_gtmenu_frame_draw_event\ng_gtmenu_frame_draw_event = s_gtmenu_mid_bss + 0x18b44\n"
    "\t.globl\tg_gtmenu_pad_state_port0\ng_gtmenu_pad_state_port0 = s_gtmenu_mid_bss + 0x18b5c\n"
    "\t.globl\tg_gtmenu_pad_state_port1\ng_gtmenu_pad_state_port1 = s_gtmenu_mid_bss + 0x18bac\n"
    "\t.globl\tg_gtmenu_back_page_name\ng_gtmenu_back_page_name = s_gtmenu_mid_bss + 0x18bfc\n"
    "\t.globl\tg_gtmenu_used_sell_car_name\ng_gtmenu_used_sell_car_name = s_gtmenu_mid_bss + 0x18c3c\n"
    "\t.globl\tg_gtmenu_carwash_prev_handler\ng_gtmenu_carwash_prev_handler = s_gtmenu_mid_bss + 0x18cbc\n"
    "\t.globl\tg_gtmenu_saveload_buf_ptr\ng_gtmenu_saveload_buf_ptr = s_gtmenu_mid_bss + 0x18cc0\n"
    "\t.globl\tg_gtmenu_us_saveload_work_buf\ng_gtmenu_us_saveload_work_buf = g_gtmenu_saveload_buf_ptr\n"
    "\t.globl\tg_gtmenu_saveload_state\ng_gtmenu_saveload_state = s_gtmenu_mid_bss + 0x18cc8\n"
    "\t.globl\tg_gtmenu_saveload_cursor\ng_gtmenu_saveload_cursor = s_gtmenu_mid_bss + 0x18cca\n"
    "\t.globl\tg_gtmenu_saveload_mode\ng_gtmenu_saveload_mode = s_gtmenu_mid_bss + 0x18ccc\n"
    "\t.globl\tg_gtmenu_saveload_page\ng_gtmenu_saveload_page = s_gtmenu_mid_bss + 0x18cce\n"
    "\t.globl\tg_gtmenu_saveload_slot\ng_gtmenu_saveload_slot = s_gtmenu_mid_bss + 0x18cd0\n"
    "\t.globl\tg_gtmenu_saveload_mc_req\ng_gtmenu_saveload_mc_req = s_gtmenu_mid_bss + 0x18cd2\n"
    "\t.globl\tg_gtmenu_us_saveload_mc_req\ng_gtmenu_us_saveload_mc_req = g_gtmenu_saveload_mc_req\n"
    "\t.globl\tg_gtmenu_saveload_mc_status\ng_gtmenu_saveload_mc_status = s_gtmenu_mid_bss + 0x18cd6\n"
    "\t.globl\tg_gtmenu_saveload_opt_boxes\ng_gtmenu_saveload_opt_boxes = s_gtmenu_mid_bss + 0x18cdc\n"
    "\t.globl\tg_gtmenu_saveload_opt_box1\ng_gtmenu_saveload_opt_box1 = s_gtmenu_mid_bss + 0x18ce4\n"
    "\t.globl\tg_gtmenu_saveload_ok_sfx\ng_gtmenu_saveload_ok_sfx = s_gtmenu_mid_bss + 0x18cec\n"
    "\t.globl\tg_gtmenu_saveload_cancel_sfx\ng_gtmenu_saveload_cancel_sfx = s_gtmenu_mid_bss + 0x18cee\n"
    "\t.globl\tg_gtmenu_saveload_prev_handler\ng_gtmenu_saveload_prev_handler = s_gtmenu_mid_bss + 0x18cf0\n"
    "\t.globl\tg_gtmenu_us_saveload_prev_handler\ng_gtmenu_us_saveload_prev_handler = g_gtmenu_saveload_prev_handler\n"
    "\t.globl\tg_gtmenu_race_info_prev_handler\ng_gtmenu_race_info_prev_handler = s_gtmenu_mid_bss + 0x18cf8\n"
    "\t.globl\tg_gtmenu_pad_input_event\ng_gtmenu_pad_input_event = s_gtmenu_mid_bss + 0x18cfc\n"
    "\t.globl\tg_gtmenu_page_saved_font_size\ng_gtmenu_page_saved_font_size = s_gtmenu_mid_bss + 0x18d14\n"
    "\t.globl\tg_sound_voice_state\ng_sound_voice_state = s_gtmenu_mid_bss + 0x18d18\n"
    "\t.globl\tg_sound_reverb_active\ng_sound_reverb_active = s_gtmenu_mid_bss + 0x18d19\n"
    "\t.globl\tg_sound_reverb_dirty\ng_sound_reverb_dirty = s_gtmenu_mid_bss + 0x18d1a\n"
    "\t.globl\tg_sound_voices\ng_sound_voices = s_gtmenu_mid_bss + 0x18d20\n"
    "\t.globl\tg_seq_state\ng_seq_state = s_gtmenu_mid_bss + 0x190e8\n"
    "\t.globl\tg_seq_tick_rate\ng_seq_tick_rate = s_gtmenu_mid_bss + 0x190ec\n"
#else
    "\t.globl\tg_gtmenu_vs_save_buf_ptr\ng_gtmenu_vs_save_buf_ptr = s_gtmenu_mid_bss\n"
    "\t.globl\tg_gtmenu_vs_state_ptr\ng_gtmenu_vs_state_ptr = s_gtmenu_mid_bss + 0x4\n"
    "\t.globl\tg_gtmenu_eu_vs_screen_state\ng_gtmenu_eu_vs_screen_state = g_gtmenu_vs_state_ptr\n"
    "\t.globl\tg_gtmenu_vs_prev_handler\ng_gtmenu_vs_prev_handler = s_gtmenu_mid_bss + 0x8\n"
    "\t.globl\tg_gtmenu_scroll_list_prev_handler\ng_gtmenu_scroll_list_prev_handler = s_gtmenu_mid_bss + 0xc\n"
    "\t.globl\tg_gtmenu_eu_default_pulse_state\ng_gtmenu_eu_default_pulse_state = s_gtmenu_mid_bss + 0x10\n"
    "\t.globl\tg_gtmenu_tune_car_preview_req\ng_gtmenu_tune_car_preview_req = s_gtmenu_mid_bss + 0x14\n"
    "\t.globl\tg_gtmenu_tune_part_preview\ng_gtmenu_tune_part_preview = s_gtmenu_mid_bss + 0x2c\n"
    "\t.globl\tg_gtmenu_tune_spec_before\ng_gtmenu_tune_spec_before = s_gtmenu_mid_bss + 0x44\n"
    "\t.globl\tg_gtmenu_tune_spec_after\ng_gtmenu_tune_spec_after = s_gtmenu_mid_bss + 0x1cc\n"
    "\t.globl\tg_gtmenu_tune_stats_before\ng_gtmenu_tune_stats_before = s_gtmenu_mid_bss + 0x354\n"
    "\t.globl\tg_gtmenu_tune_stats_after\ng_gtmenu_tune_stats_after = s_gtmenu_mid_bss + 0x3c4\n"
    "\t.globl\tg_gtmenu_eu_power_after_part\ng_gtmenu_eu_power_after_part = g_gtmenu_tune_stats_after\n"
    "\t.globl\tg_gtmenu_tune_selected_part_ptr\ng_gtmenu_tune_selected_part_ptr = s_gtmenu_mid_bss + 0x430\n"
    "\t.globl\tg_gtmenu_ot_layer0_node\ng_gtmenu_ot_layer0_node = s_gtmenu_mid_bss + 0x434\n"
    "\t.globl\tg_gtmenu_ot_layer0_ptr\ng_gtmenu_ot_layer0_ptr = s_gtmenu_mid_bss + 0x44c\n"
    "\t.globl\tg_gtmenu_ot_layer1_node\ng_gtmenu_ot_layer1_node = s_gtmenu_mid_bss + 0x450\n"
    "\t.globl\tg_gtmenu_ot_layer1_ptr\ng_gtmenu_ot_layer1_ptr = s_gtmenu_mid_bss + 0x468\n"
    "\t.globl\tg_gtmenu_ot_layer2_node\ng_gtmenu_ot_layer2_node = s_gtmenu_mid_bss + 0x46c\n"
    "\t.globl\tg_gtmenu_eu_overlay_ot_cur\ng_gtmenu_eu_overlay_ot_cur = s_gtmenu_mid_bss + 0x484\n"
    "\t.globl\tg_gtmenu_ot_pool_cfg\ng_gtmenu_ot_pool_cfg = s_gtmenu_mid_bss + 0x488\n"
    "\t.globl\tg_gtmenu_ot_pool_bufs\ng_gtmenu_ot_pool_bufs = s_gtmenu_mid_bss + 0x48c\n"
    "\t.globl\tg_gtmenu_pkt_pool_cfg\ng_gtmenu_pkt_pool_cfg = s_gtmenu_mid_bss + 0x494\n"
    "\t.globl\tg_gtmenu_showroom_car_req\ng_gtmenu_showroom_car_req = s_gtmenu_mid_bss + 0x4a4\n"
    "\t.globl\tg_gtmenu_car_file_io_buf\ng_gtmenu_car_file_io_buf = s_gtmenu_mid_bss + 0x4bc\n"
    "\t.globl\tg_gtmenu_car_model_mem_buf\ng_gtmenu_car_model_mem_buf = s_gtmenu_mid_bss + 0x44bc\n"
    "\t.globl\tg_gtmenu_car_preview_slots\ng_gtmenu_car_preview_slots = s_gtmenu_mid_bss + 0xc4bc\n"
    "\t.globl\tg_gtmenu_car_preview_viewport\ng_gtmenu_car_preview_viewport = s_gtmenu_mid_bss + 0xc97c\n"
    "\t.globl\tg_gtmenu_car_preview_flags\ng_gtmenu_car_preview_flags = s_gtmenu_mid_bss + 0xc984\n"
    "\t.globl\tg_gtmenu_car_spec_prev_handler\ng_gtmenu_car_spec_prev_handler = s_gtmenu_mid_bss + 0xc98c\n"
    "\t.globl\tg_gtmenu_jp_loaded_logo_name\ng_gtmenu_jp_loaded_logo_name = s_gtmenu_mid_bss + 0xc990\n"
    "\t.globl\tloadedLogoName\nloadedLogoName = g_gtmenu_jp_loaded_logo_name\n"
    "\t.globl\tg_gtmenu_jp_carinfo_prev_handler\ng_gtmenu_jp_carinfo_prev_handler = s_gtmenu_mid_bss + 0xc998\n"
    "\t.globl\tg_gtmenu_us_more_info_prev_handler\ng_gtmenu_us_more_info_prev_handler = g_gtmenu_jp_carinfo_prev_handler\n"
    "\t.globl\tg_gtmenu_jp_carinfo_page1_htm\ng_gtmenu_jp_carinfo_page1_htm = s_gtmenu_mid_bss + 0xc9a0\n"
    "\t.globl\tg_gtmenu_us_carinfo_page1_name\ng_gtmenu_us_carinfo_page1_name = g_gtmenu_jp_carinfo_page1_htm\n"
    "\t.globl\tg_gtmenu_jp_carinfo_page3_htm\ng_gtmenu_jp_carinfo_page3_htm = s_gtmenu_mid_bss + 0xc9e0\n"
    "\t.globl\tg_gtmenu_us_carinfo_page3_name\ng_gtmenu_us_carinfo_page3_name = g_gtmenu_jp_carinfo_page3_htm\n"
    "\t.globl\tg_gtmenu_confirm_prev_handler\ng_gtmenu_confirm_prev_handler = s_gtmenu_mid_bss + 0xca20\n"
    "\t.globl\tg_gtmenu_page_img_cache_names\ng_gtmenu_page_img_cache_names = s_gtmenu_mid_bss + 0xca24\n"
    "\t.globl\tg_gtmenu_page_img_cache_vram\ng_gtmenu_page_img_cache_vram = s_gtmenu_mid_bss + 0xca64\n"
    "\t.globl\tg_gtmenu_glyph_cache_state\ng_gtmenu_glyph_cache_state = s_gtmenu_mid_bss + 0xd2a4\n"
    "\t.globl\tg_gtmenu_glyph_vram_clear_buf\ng_gtmenu_glyph_vram_clear_buf = s_gtmenu_mid_bss + 0xf2d4\n"
    "\t.globl\tg_gtmenu_nav_rect_state\ng_gtmenu_nav_rect_state = s_gtmenu_mid_bss + 0x172d4\n"
    "\t.globl\tg_gtmenu_nav_rect_default_buf\ng_gtmenu_nav_rect_default_buf = s_gtmenu_mid_bss + 0x172d8\n"
    "\t.globl\tg_gtmenu_html_arc_base\ng_gtmenu_html_arc_base = s_gtmenu_mid_bss + 0x17474\n"
    "\t.globl\tg_gtmenu_html_name_index\ng_gtmenu_html_name_index = s_gtmenu_mid_bss + 0x1747c\n"
    "\t.globl\tg_gtmenu_html_decomp_buf\ng_gtmenu_html_decomp_buf = s_gtmenu_mid_bss + 0x18744\n"
    "\t.globl\tg_gtmenu_frame_draw_event\ng_gtmenu_frame_draw_event = s_gtmenu_mid_bss + 0x18b44\n"
    "\t.globl\tg_gtmenu_pad_state_port0\ng_gtmenu_pad_state_port0 = s_gtmenu_mid_bss + 0x18b5c\n"
    "\t.globl\tg_gtmenu_pad_state_port1\ng_gtmenu_pad_state_port1 = s_gtmenu_mid_bss + 0x18bac\n"
    "\t.globl\tg_gtmenu_back_page_name\ng_gtmenu_back_page_name = s_gtmenu_mid_bss + 0x18bfc\n"
    "\t.globl\tg_gtmenu_used_sell_car_name\ng_gtmenu_used_sell_car_name = s_gtmenu_mid_bss + 0x18c3c\n"
    "\t.globl\tg_gtmenu_carwash_prev_handler\ng_gtmenu_carwash_prev_handler = s_gtmenu_mid_bss + 0x18cbc\n"
    "\t.globl\tg_gtmenu_saveload_buf_ptr\ng_gtmenu_saveload_buf_ptr = s_gtmenu_mid_bss + 0x18cc0\n"
    "\t.globl\tg_gtmenu_eu_saveload_work_buf\ng_gtmenu_eu_saveload_work_buf = g_gtmenu_saveload_buf_ptr\n"
    "\t.globl\tg_gtmenu_saveload_state\ng_gtmenu_saveload_state = s_gtmenu_mid_bss + 0x18cc8\n"
    "\t.globl\tg_gtmenu_saveload_cursor\ng_gtmenu_saveload_cursor = s_gtmenu_mid_bss + 0x18cca\n"
    "\t.globl\tg_gtmenu_saveload_mode\ng_gtmenu_saveload_mode = s_gtmenu_mid_bss + 0x18ccc\n"
    "\t.globl\tg_gtmenu_saveload_page\ng_gtmenu_saveload_page = s_gtmenu_mid_bss + 0x18cce\n"
    "\t.globl\tg_gtmenu_saveload_slot\ng_gtmenu_saveload_slot = s_gtmenu_mid_bss + 0x18cd0\n"
    "\t.globl\tg_gtmenu_saveload_mc_req\ng_gtmenu_saveload_mc_req = s_gtmenu_mid_bss + 0x18cd2\n"
    "\t.globl\tg_gtmenu_eu_saveload_mc_req\ng_gtmenu_eu_saveload_mc_req = g_gtmenu_saveload_mc_req\n"
    "\t.globl\tg_gtmenu_saveload_mc_status\ng_gtmenu_saveload_mc_status = s_gtmenu_mid_bss + 0x18cd6\n"
    "\t.globl\tg_gtmenu_saveload_opt_boxes\ng_gtmenu_saveload_opt_boxes = s_gtmenu_mid_bss + 0x18cdc\n"
    "\t.globl\tg_gtmenu_saveload_opt_box1\ng_gtmenu_saveload_opt_box1 = s_gtmenu_mid_bss + 0x18ce4\n"
    "\t.globl\tg_gtmenu_saveload_ok_sfx\ng_gtmenu_saveload_ok_sfx = s_gtmenu_mid_bss + 0x18cec\n"
    "\t.globl\tg_gtmenu_saveload_cancel_sfx\ng_gtmenu_saveload_cancel_sfx = s_gtmenu_mid_bss + 0x18cee\n"
    "\t.globl\tg_gtmenu_saveload_prev_handler\ng_gtmenu_saveload_prev_handler = s_gtmenu_mid_bss + 0x18cf0\n"
    "\t.globl\tg_gtmenu_eu_saveload_prev_handler\ng_gtmenu_eu_saveload_prev_handler = g_gtmenu_saveload_prev_handler\n"
    "\t.globl\tg_gtmenu_race_info_prev_handler\ng_gtmenu_race_info_prev_handler = s_gtmenu_mid_bss + 0x18cf8\n"
    "\t.globl\tg_gtmenu_pad_input_event\ng_gtmenu_pad_input_event = s_gtmenu_mid_bss + 0x18cfc\n"
    "\t.globl\tg_gtmenu_page_saved_font_size\ng_gtmenu_page_saved_font_size = s_gtmenu_mid_bss + 0x18d14\n"
    "\t.globl\tg_sound_voice_state\ng_sound_voice_state = s_gtmenu_mid_bss + 0x18d18\n"
    "\t.globl\tg_sound_reverb_active\ng_sound_reverb_active = s_gtmenu_mid_bss + 0x18d19\n"
    "\t.globl\tg_sound_reverb_dirty\ng_sound_reverb_dirty = s_gtmenu_mid_bss + 0x18d1a\n"
    "\t.globl\tg_sound_voices\ng_sound_voices = s_gtmenu_mid_bss + 0x18d20\n"
    "\t.globl\tg_seq_state\ng_seq_state = s_gtmenu_mid_bss + 0x190e8\n"
    "\t.globl\tg_seq_tick_rate\ng_seq_tick_rate = s_gtmenu_mid_bss + 0x190ec\n"
#endif
);
