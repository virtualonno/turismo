/* Japan low .bss globals. */
#include "bss_layout.h"
#include "spu_voice.h"
#include "sequencer.h"

BSS_ASSERT(sizeof(struct SpuVoiceState) == 968);
BSS_ASSERT(sizeof(struct GtosSequencer) == 724);

struct GtmenuJpLowBss {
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
};
BSS_ASSERT(sizeof(struct GtmenuJpLowBss) == 0x19408);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpLowBss, g_gtmenu_car_file_io_buf) == 0x4f4);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpLowBss, g_gtmenu_car_model_mem_buf) == 0x44f4);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpLowBss, g_gtmenu_glyph_cache_state) == 0xd31c);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpLowBss, g_gtmenu_glyph_vram_clear_buf) == 0xf34c);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpLowBss, g_gtmenu_html_name_index) == 0x174f4);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpLowBss, spu_voice_mgr) == 0x18d58);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpLowBss, sequencer) == 0x19128);

static struct GtmenuJpLowBss s_gtmenu_jp_bss;

asm(
    "\t.globl\tg_gtmenu_vs_save_buf_ptr\ng_gtmenu_vs_save_buf_ptr = s_gtmenu_jp_bss\n"
    "\t.globl\tg_gtmenu_vs_state_ptr\ng_gtmenu_vs_state_ptr = s_gtmenu_jp_bss + 0x4\n"
    "\t.globl\tg_gtmenu_vs_prev_handler\ng_gtmenu_vs_prev_handler = s_gtmenu_jp_bss + 0x8\n"
    "\t.globl\tg_gtmenu_scroll_list_prev_handler\ng_gtmenu_scroll_list_prev_handler = s_gtmenu_jp_bss + 0xc\n"
    "\t.globl\tg_gtmenu_default_pulse_state\ng_gtmenu_default_pulse_state = s_gtmenu_jp_bss + 0x10\n"
    "\t.globl\tg_gtmenu_saveload_buf_ptr\ng_gtmenu_saveload_buf_ptr = s_gtmenu_jp_bss + 0x14\n"
    "\t.globl\tg_gtmenu_eu_saveload_work_buf\ng_gtmenu_eu_saveload_work_buf = g_gtmenu_saveload_buf_ptr\n"
    "\t.globl\tg_gtmenu_saveload_state\ng_gtmenu_saveload_state = s_gtmenu_jp_bss + 0x1c\n"
    "\t.globl\tg_gtmenu_saveload_cursor\ng_gtmenu_saveload_cursor = s_gtmenu_jp_bss + 0x1e\n"
    "\t.globl\tg_gtmenu_saveload_mode\ng_gtmenu_saveload_mode = s_gtmenu_jp_bss + 0x20\n"
    "\t.globl\tg_gtmenu_saveload_page\ng_gtmenu_saveload_page = s_gtmenu_jp_bss + 0x22\n"
    "\t.globl\tg_gtmenu_saveload_slot\ng_gtmenu_saveload_slot = s_gtmenu_jp_bss + 0x24\n"
    "\t.globl\tg_gtmenu_saveload_mc_req\ng_gtmenu_saveload_mc_req = s_gtmenu_jp_bss + 0x26\n"
    "\t.globl\tg_gtmenu_eu_saveload_mc_req\ng_gtmenu_eu_saveload_mc_req = g_gtmenu_saveload_mc_req\n"
    "\t.globl\tg_gtmenu_saveload_mc_status\ng_gtmenu_saveload_mc_status = s_gtmenu_jp_bss + 0x2a\n"
    "\t.globl\tg_gtmenu_saveload_opt_boxes\ng_gtmenu_saveload_opt_boxes = s_gtmenu_jp_bss + 0x30\n"
    "\t.globl\tg_gtmenu_saveload_opt_box1\ng_gtmenu_saveload_opt_box1 = s_gtmenu_jp_bss + 0x38\n"
    "\t.globl\tg_gtmenu_saveload_ok_sfx\ng_gtmenu_saveload_ok_sfx = s_gtmenu_jp_bss + 0x40\n"
    "\t.globl\tg_gtmenu_saveload_cancel_sfx\ng_gtmenu_saveload_cancel_sfx = s_gtmenu_jp_bss + 0x42\n"
    "\t.globl\tg_gtmenu_saveload_prev_handler\ng_gtmenu_saveload_prev_handler = s_gtmenu_jp_bss + 0x44\n"
    "\t.globl\tg_gtmenu_eu_saveload_prev_handler\ng_gtmenu_eu_saveload_prev_handler = g_gtmenu_saveload_prev_handler\n"
    "\t.globl\tg_gtmenu_tune_car_preview_req\ng_gtmenu_tune_car_preview_req = s_gtmenu_jp_bss + 0x4c\n"
    "\t.globl\tg_gtmenu_tune_part_preview\ng_gtmenu_tune_part_preview = s_gtmenu_jp_bss + 0x64\n"
    "\t.globl\tg_gtmenu_tune_spec_before\ng_gtmenu_tune_spec_before = s_gtmenu_jp_bss + 0x7c\n"
    "\t.globl\tg_gtmenu_tune_spec_after\ng_gtmenu_tune_spec_after = s_gtmenu_jp_bss + 0x204\n"
    "\t.globl\tg_gtmenu_tune_stats_before\ng_gtmenu_tune_stats_before = s_gtmenu_jp_bss + 0x38c\n"
    "\t.globl\tg_gtmenu_tune_stats_after\ng_gtmenu_tune_stats_after = s_gtmenu_jp_bss + 0x3fc\n"
    "\t.globl\tg_gtmenu_tune_selected_part_ptr\ng_gtmenu_tune_selected_part_ptr = s_gtmenu_jp_bss + 0x468\n"
    "\t.globl\tg_gtmenu_ot_layer0_node\ng_gtmenu_ot_layer0_node = s_gtmenu_jp_bss + 0x46c\n"
    "\t.globl\tg_gtmenu_ot_layer0_ptr\ng_gtmenu_ot_layer0_ptr = s_gtmenu_jp_bss + 0x484\n"
    "\t.globl\tg_gtmenu_ot_layer1_node\ng_gtmenu_ot_layer1_node = s_gtmenu_jp_bss + 0x488\n"
    "\t.globl\tg_gtmenu_ot_layer1_ptr\ng_gtmenu_ot_layer1_ptr = s_gtmenu_jp_bss + 0x4a0\n"
    "\t.globl\tg_gtmenu_ot_layer2_node\ng_gtmenu_ot_layer2_node = s_gtmenu_jp_bss + 0x4a4\n"
    "\t.globl\tg_gtmenu_ot_layer2_ptr\ng_gtmenu_ot_layer2_ptr = s_gtmenu_jp_bss + 0x4bc\n"
    "\t.globl\tg_gtmenu_ot_pool_cfg\ng_gtmenu_ot_pool_cfg = s_gtmenu_jp_bss + 0x4c0\n"
    "\t.globl\tg_gtmenu_ot_pool_bufs\ng_gtmenu_ot_pool_bufs = s_gtmenu_jp_bss + 0x4c4\n"
    "\t.globl\tg_gtmenu_pkt_pool_cfg\ng_gtmenu_pkt_pool_cfg = s_gtmenu_jp_bss + 0x4cc\n"
    "\t.globl\tg_gtmenu_showroom_car_req\ng_gtmenu_showroom_car_req = s_gtmenu_jp_bss + 0x4dc\n"
    "\t.globl\tg_gtmenu_car_file_io_buf\ng_gtmenu_car_file_io_buf = s_gtmenu_jp_bss + 0x4f4\n"
    "\t.globl\tg_gtmenu_car_model_mem_buf\ng_gtmenu_car_model_mem_buf = s_gtmenu_jp_bss + 0x44f4\n"
    "\t.globl\tg_gtmenu_car_preview_slots\ng_gtmenu_car_preview_slots = s_gtmenu_jp_bss + 0xc4f4\n"
    "\t.globl\tg_gtmenu_car_preview_viewport\ng_gtmenu_car_preview_viewport = s_gtmenu_jp_bss + 0xc9b4\n"
    "\t.globl\tg_gtmenu_car_preview_flags\ng_gtmenu_car_preview_flags = s_gtmenu_jp_bss + 0xc9bc\n"
    "\t.globl\tg_gtmenu_jp_loaded_logo_name\ng_gtmenu_jp_loaded_logo_name = s_gtmenu_jp_bss + 0xc9c4\n"
    "\t.globl\tg_gtmenu_jp_carinfo_prev_handler\ng_gtmenu_jp_carinfo_prev_handler = s_gtmenu_jp_bss + 0xc9cc\n"
    "\t.globl\tg_gtmenu_jp_carinfo_page1_htm\ng_gtmenu_jp_carinfo_page1_htm = s_gtmenu_jp_bss + 0xc9d4\n"
    "\t.globl\tg_gtmenu_jp_carinfo_page2_htm\ng_gtmenu_jp_carinfo_page2_htm = s_gtmenu_jp_bss + 0xca14\n"
    "\t.globl\tg_gtmenu_jp_carinfo_page3_htm\ng_gtmenu_jp_carinfo_page3_htm = s_gtmenu_jp_bss + 0xca54\n"
    "\t.globl\tg_gtmenu_car_spec_prev_handler\ng_gtmenu_car_spec_prev_handler = s_gtmenu_jp_bss + 0xca94\n"
    "\t.globl\tg_gtmenu_confirm_prev_handler\ng_gtmenu_confirm_prev_handler = s_gtmenu_jp_bss + 0xca98\n"
    "\t.globl\tg_gtmenu_page_img_cache_names\ng_gtmenu_page_img_cache_names = s_gtmenu_jp_bss + 0xca9c\n"
    "\t.globl\tg_gtmenu_page_img_cache_vram\ng_gtmenu_page_img_cache_vram = s_gtmenu_jp_bss + 0xcadc\n"
    "\t.globl\tg_gtmenu_glyph_cache_state\ng_gtmenu_glyph_cache_state = s_gtmenu_jp_bss + 0xd31c\n"
    "\t.globl\tg_gtmenu_glyph_vram_clear_buf\ng_gtmenu_glyph_vram_clear_buf = s_gtmenu_jp_bss + 0xf34c\n"
    "\t.globl\tg_gtmenu_nav_rect_state\ng_gtmenu_nav_rect_state = s_gtmenu_jp_bss + 0x1734c\n"
    "\t.globl\tg_gtmenu_nav_rect_default_buf\ng_gtmenu_nav_rect_default_buf = s_gtmenu_jp_bss + 0x17350\n"
    "\t.globl\tg_gtmenu_html_arc_base\ng_gtmenu_html_arc_base = s_gtmenu_jp_bss + 0x174ec\n"
    "\t.globl\tg_gtmenu_html_name_index\ng_gtmenu_html_name_index = s_gtmenu_jp_bss + 0x174f4\n"
    "\t.globl\tg_gtmenu_html_decomp_buf\ng_gtmenu_html_decomp_buf = s_gtmenu_jp_bss + 0x187bc\n"
    "\t.globl\tg_gtmenu_frame_draw_event\ng_gtmenu_frame_draw_event = s_gtmenu_jp_bss + 0x18bbc\n"
    "\t.globl\tg_gtmenu_pad_state_port0\ng_gtmenu_pad_state_port0 = s_gtmenu_jp_bss + 0x18bd4\n"
    "\t.globl\tg_gtmenu_pad_state_port1\ng_gtmenu_pad_state_port1 = s_gtmenu_jp_bss + 0x18c24\n"
    "\t.globl\tg_gtmenu_back_page_name\ng_gtmenu_back_page_name = s_gtmenu_jp_bss + 0x18c74\n"
    "\t.globl\tg_gtmenu_used_sell_car_name\ng_gtmenu_used_sell_car_name = s_gtmenu_jp_bss + 0x18cb4\n"
    "\t.globl\tg_gtmenu_carwash_prev_handler\ng_gtmenu_carwash_prev_handler = s_gtmenu_jp_bss + 0x18d34\n"
    "\t.globl\tg_gtmenu_race_info_prev_handler\ng_gtmenu_race_info_prev_handler = s_gtmenu_jp_bss + 0x18d38\n"
    "\t.globl\tg_gtmenu_pad_input_event\ng_gtmenu_pad_input_event = s_gtmenu_jp_bss + 0x18d3c\n"
    "\t.globl\tg_gtmenu_page_saved_font_size\ng_gtmenu_page_saved_font_size = s_gtmenu_jp_bss + 0x18d54\n"
    "\t.globl\tg_sound_voice_state\ng_sound_voice_state = s_gtmenu_jp_bss + 0x18d58\n"
    "\t.globl\tg_sound_reverb_active\ng_sound_reverb_active = s_gtmenu_jp_bss + 0x18d59\n"
    "\t.globl\tg_sound_reverb_dirty\ng_sound_reverb_dirty = s_gtmenu_jp_bss + 0x18d5a\n"
    "\t.globl\tg_sound_voices\ng_sound_voices = s_gtmenu_jp_bss + 0x18d60\n"
    "\t.globl\tg_seq_state\ng_seq_state = s_gtmenu_jp_bss + 0x19128\n"
    "\t.globl\tg_seq_tick_rate\ng_seq_tick_rate = s_gtmenu_jp_bss + 0x1912c\n"
);
