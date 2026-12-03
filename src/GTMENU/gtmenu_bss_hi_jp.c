/* GTMENU Japan high .bss globals. */
#include "bss_layout.h"

union GtmenuJpSystemDatSlot {
    unsigned char raw[0x4000];
    struct {
        unsigned char hdr_00[0x0e];
        short carcode_count;
        unsigned char hdr_10[0x14];
        void *carcode_table;
        void *car_colors_ptr;
        unsigned char payload[0x3fd4];
    } fields;
};

BSS_ASSERT(sizeof(union GtmenuJpSystemDatSlot) == 0x4000);
BSS_ASSERT(BSS_OFFSETOF(union GtmenuJpSystemDatSlot, fields.carcode_count) == 0x0e);
BSS_ASSERT(BSS_OFFSETOF(union GtmenuJpSystemDatSlot, fields.carcode_table) == 0x24);
BSS_ASSERT(BSS_OFFSETOF(union GtmenuJpSystemDatSlot, fields.car_colors_ptr) == 0x28);

struct GtmenuJpHiBss {
    unsigned char g_crt_main_argc[0x4];
    unsigned char g_crt_main_argv[0x8];
    char g_gtmenu_gtos_player_state[0x40];
    char g_gtmenu_save_payload[0x4];
    int g_gtmenu_player_credits;
    int g_gtmenu_game_day;
    unsigned char bss_padding_1[0xc];
    unsigned char g_gtmenu_selected_garage_idx[0x2];
    short g_gtmenu_garage_car_count;
    unsigned char g_gtmenu_garage_car_prices[0x190];
    char g_gtmenu_garage_cars[0x2580];
    char g_gtmenu_owned_parts_bitfield[0x1940];
    char g_gtmenu_cup_results[0x2aac];
    char g_gtmenu_player_records_tail[0x90];
    int g_gtmenu_unlock_flags;
    int g_gtmenu_return_entry_mode;
    unsigned char bss_padding_2[0x4];
    struct { int mode; unsigned char pad_tail[0x47e0]; } launch_game_mode;
    int g_gtmenu_cursor_target_y;
    int g_gtmenu_cursor_cur_x;
    int g_gtmenu_nav_rect_count;
    int g_gtmenu_cursor_cur_y;
    int g_gtmenu_cursor_focused_idx;
    int g_gtmenu_nav_rects;
    int g_gtmenu_cursor_target_x;
    unsigned char bss_padding_3[0xc];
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
    unsigned char bss_padding_4[0x8];
    short g_gtmenu_prev_page_id;
    short g_gtmenu_cur_maker_id;
    short g_gtmenu_cur_page_id;
    short g_gtmenu_cur_page_sub_id;
    unsigned char bss_padding_5[0x8];
    char g_gtmenu_carinfo_perf_stats[0x70];
    char g_gtmenu_carinfo_car_spec[0x5a];
    short g_gtmenu_carinfo_car_weight;
    unsigned char bss_padding_6[0x130];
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
    unsigned char bss_padding_7[0xc];
    void *g_gtmenu_page_active_table_node;
    void *g_gtmenu_page_cell_cursor;
    unsigned char bss_padding_8[0x8];
    unsigned char g_gtmenu_page_table_row_counts[0x38];
    int g_gtmenu_raw_arc_base;
    unsigned char bss_padding_9[0x8];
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
    char g_gtmenu_jp_pulse_init_state[0x4];
    int g_gtmenu_last_html_arc_idx;
    unsigned char bss_padding_10[0x8];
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
    unsigned char bss_padding_11[0x1];
    char g_gtmenu_input_repeat_cfg[0x8];
    short g_gtmenu_pointer_x;
    short g_gtmenu_pointer_y;
    unsigned char bss_padding_12[0x8];
    unsigned char g_gtmenu_pointer_min_x[0x2];
    unsigned char g_gtmenu_pointer_min_y[0x2];
    unsigned char g_gtmenu_pointer_max_x[0x2];
    unsigned char g_gtmenu_pointer_max_y[0xa];
    char g_gtmenu_cd_dir_sector_buf[0x800];
    char g_gtmenu_cd_dir_cached_path[0x80];
    int g_gtmenu_pkt_pool_size;
    int g_gtos_gpu_pkt_ptr;
    int g_gtmenu_pkt_end;
    unsigned char bss_padding_13[0x4];
    unsigned char g_gtmenu_pkt_pool_bases[0x8];
    int g_gtmenu_pkt_pool_idx;
    unsigned char bss_padding_14[0x4];
    char g_gtmenu_disp_state[0x57];
    char g_gtmenu_disp_draw0_isbg[0xa9];
    int g_gtmenu_disp_mask_state;
    int g_gtmenu_disp_vsync_mode;
    unsigned int g_gtmenu_cd_read_bytes_rem;
    int g_gtmenu_cd_cur_sector_lba;
    void *g_gtmenu_cd_read_dst_ptr;
    unsigned char bss_padding_15[0x4];
    void *g_gtmenu_cd_last_cmd_param;
    unsigned char g_gtmenu_cd_last_cmd_code;
    unsigned char bss_padding_16[0x3];
    int g_gtmenu_cd_last_status_word;
    unsigned char bss_padding_17[0x4];
    int g_gtmenu_loop_vsync_hook;
    int g_gtmenu_loop_vblank_count;
    void *g_gtmenu_loop_hooks_ptr;
    int g_gtmenu_loop_frame_ticks;
    unsigned char bss_padding_18[0x8];
    unsigned char g_gtmenu_ot_pool[0x14];
    short g_gtmenu_car_file_tpage_limit;
    short g_gtmenu_car_file_clut_limit;
    void *g_gtmenu_car_file_tpages;
    int g_gtmenu_car_file_arc_hdr;
    void *g_gtmenu_car_file_path;
    char g_gtmenu_car_file_arc_lba[0x4];
    void *g_gtmenu_car_file_cluts;
    unsigned char bss_padding_19[0x4];
    unsigned char g_gtmenu_cd_toc_entries[0xd0];
    unsigned char g_gtmenu_mc_bios_events[0x20];
    int g_gtmenu_mc_wait_idle_cb;
    unsigned char bss_padding_20[0xc];
    char g_gtmenu_pad_dma_buf[0x80];
    char g_gtmenu_pad_latched_buf[0x1];
    unsigned char g_gtmenu_pad_latched_type_byte[0x83];
    int g_gtmenu_vsync_session_frames;
    int g_gtmenu_vsync_tick_counter;
    unsigned char bss_padding_21[0x4];
    char g_gtmenu_pad_poll_state[0x60];
    unsigned char sdk_padFuncNextPort[0x4];
    unsigned char sdk_padFuncGetTxd[0x4];
    unsigned char sdk_padFuncPort2Info[0x4];
    unsigned char sdk_padFuncClrInfo[0x4];
    unsigned char sdk_padFuncIntGun[0x4];
    unsigned char sdk_padFuncSetGunPort[0x4];
    unsigned char sdk_padFuncGetGunPos[0x4];
    unsigned char sdk_padFuncChkEng[0x4];
    unsigned char sdk_padFuncPtr2Port[0x4];
    unsigned char sdk_padFuncCurrLimit[0x4];
    unsigned char sdk_padFuncSendAuto[0x8];
    unsigned char crt_ctor_list__[0xc];
    unsigned char crt_dtor_list__[0x4];
    union GtmenuJpSystemDatSlot system_dat_buf;
};
BSS_ASSERT(sizeof(struct GtmenuJpHiBss) == 0x106bc);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpHiBss, g_crt_main_argc) == 0x0);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpHiBss, g_gtmenu_garage_cars) == 0x1f8);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpHiBss, g_gtmenu_owned_parts_bitfield) == 0x2778);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpHiBss, g_gtmenu_cup_results) == 0x40b8);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpHiBss, launch_game_mode) == 0x6c00);
BSS_ASSERT(BSS_OFFSETOF(struct GtmenuJpHiBss, system_dat_buf) == 0xc6bc);

static struct GtmenuJpHiBss s_gtmenu_jp_hi_bss;

asm(
    "\t.globl\tg_crt_main_argc\ng_crt_main_argc = s_gtmenu_jp_hi_bss\n"
    "\t.globl\tg_crt_main_argv\ng_crt_main_argv = s_gtmenu_jp_hi_bss + 0x4\n"
    "\t.globl\tg_gtmenu_gtos_player_state\ng_gtmenu_gtos_player_state = s_gtmenu_jp_hi_bss + 0xc\n"
    "\t.globl\tg_gtmenu_save_payload\ng_gtmenu_save_payload = s_gtmenu_jp_hi_bss + 0x4c\n"
    "\t.globl\tg_gtmenu_player_credits\ng_gtmenu_player_credits = s_gtmenu_jp_hi_bss + 0x50\n"
    "\t.globl\tg_gtmenu_game_day\ng_gtmenu_game_day = s_gtmenu_jp_hi_bss + 0x54\n"
    "\t.globl\tg_gtmenu_selected_garage_idx\ng_gtmenu_selected_garage_idx = s_gtmenu_jp_hi_bss + 0x64\n"
    "\t.globl\tg_gtmenu_garage_car_count\ng_gtmenu_garage_car_count = s_gtmenu_jp_hi_bss + 0x66\n"
    "\t.globl\tg_gtmenu_garage_car_prices\ng_gtmenu_garage_car_prices = s_gtmenu_jp_hi_bss + 0x68\n"
    "\t.globl\tg_gtmenu_garage_cars\ng_gtmenu_garage_cars = s_gtmenu_jp_hi_bss + 0x1f8\n"
    "\t.globl\tg_gtmenu_owned_parts_bitfield\ng_gtmenu_owned_parts_bitfield = s_gtmenu_jp_hi_bss + 0x2778\n"
    "\t.globl\tg_gtmenu_cup_results\ng_gtmenu_cup_results = s_gtmenu_jp_hi_bss + 0x40b8\n"
    "\t.globl\tg_gtmenu_player_records_tail\ng_gtmenu_player_records_tail = s_gtmenu_jp_hi_bss + 0x6b64\n"
    "\t.globl\tg_gtmenu_unlock_flags\ng_gtmenu_unlock_flags = s_gtmenu_jp_hi_bss + 0x6bf4\n"
    "\t.globl\tg_gtmenu_return_entry_mode\ng_gtmenu_return_entry_mode = s_gtmenu_jp_hi_bss + 0x6bf8\n"
    "\t.globl\tg_gtmenu_launch_game_mode\ng_gtmenu_launch_game_mode = s_gtmenu_jp_hi_bss + 0x6c00\n"
    "\t.globl\tg_gtmenu_cursor_target_y\ng_gtmenu_cursor_target_y = s_gtmenu_jp_hi_bss + 0xb3e4\n"
    "\t.globl\tg_gtmenu_cursor_cur_x\ng_gtmenu_cursor_cur_x = s_gtmenu_jp_hi_bss + 0xb3e8\n"
    "\t.globl\tg_gtmenu_nav_rect_count\ng_gtmenu_nav_rect_count = s_gtmenu_jp_hi_bss + 0xb3ec\n"
    "\t.globl\tg_gtmenu_cursor_cur_y\ng_gtmenu_cursor_cur_y = s_gtmenu_jp_hi_bss + 0xb3f0\n"
    "\t.globl\tg_gtmenu_cursor_focused_idx\ng_gtmenu_cursor_focused_idx = s_gtmenu_jp_hi_bss + 0xb3f4\n"
    "\t.globl\tg_gtmenu_nav_rects\ng_gtmenu_nav_rects = s_gtmenu_jp_hi_bss + 0xb3f8\n"
    "\t.globl\tg_gtmenu_cursor_target_x\ng_gtmenu_cursor_target_x = s_gtmenu_jp_hi_bss + 0xb3fc\n"
    "\t.globl\tg_gtmenu_browser_config\ng_gtmenu_browser_config = s_gtmenu_jp_hi_bss + 0xb40c\n"
    "\t.globl\tg_gtmenu_gfx_pool_config\ng_gtmenu_gfx_pool_config = s_gtmenu_jp_hi_bss + 0xb410\n"
    "\t.globl\tg_gtmenu_page_screen_cfg\ng_gtmenu_page_screen_cfg = s_gtmenu_jp_hi_bss + 0xb41c\n"
    "\t.globl\tg_gtmenu_input_viewport_dims\ng_gtmenu_input_viewport_dims = s_gtmenu_jp_hi_bss + 0xb420\n"
    "\t.globl\tg_gtmenu_page_default_bounds\ng_gtmenu_page_default_bounds = s_gtmenu_jp_hi_bss + 0xb424\n"
    "\t.globl\tg_gtmenu_page_body_font_cfg\ng_gtmenu_page_body_font_cfg = s_gtmenu_jp_hi_bss + 0xb42c\n"
    "\t.globl\tg_gtmenu_page_h1_font_size\ng_gtmenu_page_h1_font_size = s_gtmenu_jp_hi_bss + 0xb434\n"
    "\t.globl\tg_gtmenu_page_h2_font_size\ng_gtmenu_page_h2_font_size = s_gtmenu_jp_hi_bss + 0xb438\n"
    "\t.globl\tg_gtmenu_page_h3_font_size\ng_gtmenu_page_h3_font_size = s_gtmenu_jp_hi_bss + 0xb43c\n"
    "\t.globl\tg_gtmenu_page_h4_font_size\ng_gtmenu_page_h4_font_size = s_gtmenu_jp_hi_bss + 0xb440\n"
    "\t.globl\tg_gtmenu_page_h5_font_size\ng_gtmenu_page_h5_font_size = s_gtmenu_jp_hi_bss + 0xb444\n"
    "\t.globl\tg_gtmenu_page_hr_default_height\ng_gtmenu_page_hr_default_height = s_gtmenu_jp_hi_bss + 0xb448\n"
    "\t.globl\tg_gtmenu_page_table_defaults\ng_gtmenu_page_table_defaults = s_gtmenu_jp_hi_bss + 0xb44a\n"
    "\t.globl\tg_gtmenu_bg_img_vram_pos\ng_gtmenu_bg_img_vram_pos = s_gtmenu_jp_hi_bss + 0xb474\n"
    "\t.globl\tg_gtmenu_inline_img_vram_alloc\ng_gtmenu_inline_img_vram_alloc = s_gtmenu_jp_hi_bss + 0xb47c\n"
    "\t.globl\tg_gtmenu_glyph_cache_vram_cfg\ng_gtmenu_glyph_cache_vram_cfg = s_gtmenu_jp_hi_bss + 0xb488\n"
    "\t.globl\tg_gtmenu_gamemode_page_name\ng_gtmenu_gamemode_page_name = s_gtmenu_jp_hi_bss + 0xb518\n"
    "\t.globl\tg_gtmenu_nameentry_page_name\ng_gtmenu_nameentry_page_name = s_gtmenu_jp_hi_bss + 0xb590\n"
    "\t.globl\tg_gtmenu_cursor_clip_rects\ng_gtmenu_cursor_clip_rects = s_gtmenu_jp_hi_bss + 0xb62c\n"
    "\t.globl\tg_gtmenu_cursor_settle_frames\ng_gtmenu_cursor_settle_frames = s_gtmenu_jp_hi_bss + 0xb63c\n"
    "\t.globl\tg_gtmenu_title_idle_frames\ng_gtmenu_title_idle_frames = s_gtmenu_jp_hi_bss + 0xb63e\n"
    "\t.globl\tg_gtmenu_active_event_handler\ng_gtmenu_active_event_handler = s_gtmenu_jp_hi_bss + 0xb640\n"
    "\t.globl\tg_gtmenu_eu_active_event_handler\ng_gtmenu_eu_active_event_handler = g_gtmenu_active_event_handler\n"
    "\t.globl\tg_gtmenu_prev_page_id\ng_gtmenu_prev_page_id = s_gtmenu_jp_hi_bss + 0xb64c\n"
    "\t.globl\tg_gtmenu_eu_prev_page_id\ng_gtmenu_eu_prev_page_id = g_gtmenu_prev_page_id\n"
    "\t.globl\tg_gtmenu_cur_maker_id\ng_gtmenu_cur_maker_id = s_gtmenu_jp_hi_bss + 0xb64e\n"
    "\t.globl\tg_gtmenu_cur_page_id\ng_gtmenu_cur_page_id = s_gtmenu_jp_hi_bss + 0xb650\n"
    "\t.globl\tg_gtmenu_eu_cur_page_id\ng_gtmenu_eu_cur_page_id = g_gtmenu_cur_page_id\n"
    "\t.globl\tg_gtmenu_cur_page_sub_id\ng_gtmenu_cur_page_sub_id = s_gtmenu_jp_hi_bss + 0xb652\n"
    "\t.globl\tg_gtmenu_carinfo_perf_stats\ng_gtmenu_carinfo_perf_stats = s_gtmenu_jp_hi_bss + 0xb65c\n"
    "\t.globl\tg_gtmenu_carinfo_car_spec\ng_gtmenu_carinfo_car_spec = s_gtmenu_jp_hi_bss + 0xb6cc\n"
    "\t.globl\tg_gtmenu_carinfo_car_weight\ng_gtmenu_carinfo_car_weight = s_gtmenu_jp_hi_bss + 0xb726\n"
    "\t.globl\tg_gtmenu_page_layout\ng_gtmenu_page_layout = s_gtmenu_jp_hi_bss + 0xb858\n"
    "\t.globl\tg_gtmenu_page_doc_list\ng_gtmenu_page_doc_list = s_gtmenu_jp_hi_bss + 0xb85c\n"
    "\t.globl\tg_gtmenu_page_cursor_state\ng_gtmenu_page_cursor_state = s_gtmenu_jp_hi_bss + 0xb860\n"
    "\t.globl\tg_gtmenu_page_cursor_y\ng_gtmenu_page_cursor_y = s_gtmenu_jp_hi_bss + 0xb862\n"
    "\t.globl\tg_gtmenu_page_parse_flags\ng_gtmenu_page_parse_flags = s_gtmenu_jp_hi_bss + 0xb868\n"
    "\t.globl\tg_gtmenu_page_link_color\ng_gtmenu_page_link_color = s_gtmenu_jp_hi_bss + 0xb87c\n"
    "\t.globl\tg_gtmenu_page_alink_color\ng_gtmenu_page_alink_color = s_gtmenu_jp_hi_bss + 0xb880\n"
    "\t.globl\tg_gtmenu_page_vlink_color\ng_gtmenu_page_vlink_color = s_gtmenu_jp_hi_bss + 0xb884\n"
    "\t.globl\tg_gtmenu_page_body_text_color\ng_gtmenu_page_body_text_color = s_gtmenu_jp_hi_bss + 0xb888\n"
    "\t.globl\tg_gtmenu_page_cur_text_color\ng_gtmenu_page_cur_text_color = s_gtmenu_jp_hi_bss + 0xb88c\n"
    "\t.globl\tg_gtmenu_page_bg_color\ng_gtmenu_page_bg_color = s_gtmenu_jp_hi_bss + 0xb890\n"
    "\t.globl\tg_gtmenu_page_link_rects\ng_gtmenu_page_link_rects = s_gtmenu_jp_hi_bss + 0xb894\n"
    "\t.globl\tg_gtmenu_link_group_list\ng_gtmenu_link_group_list = s_gtmenu_jp_hi_bss + 0xb89c\n"
    "\t.globl\tg_gtmenu_link_group_tail\ng_gtmenu_link_group_tail = s_gtmenu_jp_hi_bss + 0xb8a0\n"
    "\t.globl\tg_gtmenu_nav_rects_built\ng_gtmenu_nav_rects_built = s_gtmenu_jp_hi_bss + 0xb8a4\n"
    "\t.globl\tg_gtmenu_page_font_width\ng_gtmenu_page_font_width = s_gtmenu_jp_hi_bss + 0xb8a8\n"
    "\t.globl\tg_gtmenu_page_font_vmetrics\ng_gtmenu_page_font_vmetrics = s_gtmenu_jp_hi_bss + 0xb8aa\n"
    "\t.globl\tg_gtmenu_page_line_margins\ng_gtmenu_page_line_margins = s_gtmenu_jp_hi_bss + 0xb8b0\n"
    "\t.globl\tg_gtmenu_page_pending_bg_node\ng_gtmenu_page_pending_bg_node = s_gtmenu_jp_hi_bss + 0xb8c4\n"
    "\t.globl\tg_gtmenu_page_prev_drawn_node\ng_gtmenu_page_prev_drawn_node = s_gtmenu_jp_hi_bss + 0xb8c8\n"
    "\t.globl\tg_gtmenu_page_last_drawn_nodes\ng_gtmenu_page_last_drawn_nodes = s_gtmenu_jp_hi_bss + 0xb8cc\n"
    "\t.globl\tg_gtmenu_hovered_link_cmd\ng_gtmenu_hovered_link_cmd = s_gtmenu_jp_hi_bss + 0xb8e8\n"
    "\t.globl\tg_gtmenu_page_active_table_node\ng_gtmenu_page_active_table_node = s_gtmenu_jp_hi_bss + 0xb8f8\n"
    "\t.globl\tg_gtmenu_page_cell_cursor\ng_gtmenu_page_cell_cursor = s_gtmenu_jp_hi_bss + 0xb8fc\n"
    "\t.globl\tg_gtmenu_page_table_row_counts\ng_gtmenu_page_table_row_counts = s_gtmenu_jp_hi_bss + 0xb908\n"
    "\t.globl\tg_gtmenu_raw_arc_base\ng_gtmenu_raw_arc_base = s_gtmenu_jp_hi_bss + 0xb940\n"
    "\t.globl\tg_gtmenu_kanji_font_state\ng_gtmenu_kanji_font_state = s_gtmenu_jp_hi_bss + 0xb94c\n"
    "\t.globl\tg_gtmenu_kanji_font_rgb\ng_gtmenu_kanji_font_rgb = s_gtmenu_jp_hi_bss + 0xb958\n"
    "\t.globl\tg_gtmenu_kanji_font_gpu_code\ng_gtmenu_kanji_font_gpu_code = s_gtmenu_jp_hi_bss + 0xb95b\n"
    "\t.globl\tg_gtmenu_ascii_font_state\ng_gtmenu_ascii_font_state = s_gtmenu_jp_hi_bss + 0xb96c\n"
    "\t.globl\tg_gtmenu_ascii_font_base_clut\ng_gtmenu_ascii_font_base_clut = s_gtmenu_jp_hi_bss + 0xb974\n"
    "\t.globl\tg_gtmenu_ascii_font_tpage\ng_gtmenu_ascii_font_tpage = s_gtmenu_jp_hi_bss + 0xb976\n"
    "\t.globl\tg_gtmenu_ascii_font_color\ng_gtmenu_ascii_font_color = s_gtmenu_jp_hi_bss + 0xb978\n"
    "\t.globl\tg_gtmenu_ascii_font_gpu_code\ng_gtmenu_ascii_font_gpu_code = s_gtmenu_jp_hi_bss + 0xb97b\n"
    "\t.globl\tg_gtmenu_ascii_font_pen_x\ng_gtmenu_ascii_font_pen_x = s_gtmenu_jp_hi_bss + 0xb97c\n"
    "\t.globl\tg_gtmenu_ascii_font_pen_y\ng_gtmenu_ascii_font_pen_y = s_gtmenu_jp_hi_bss + 0xb97e\n"
    "\t.globl\tg_gtmenu_ascii_font_ot_tail\ng_gtmenu_ascii_font_ot_tail = s_gtmenu_jp_hi_bss + 0xb980\n"
    "\t.globl\tg_gtmenu_ascii_font_clut\ng_gtmenu_ascii_font_clut = s_gtmenu_jp_hi_bss + 0xb984\n"
    "\t.globl\tg_gtmenu_ascii_font_id\ng_gtmenu_ascii_font_id = s_gtmenu_jp_hi_bss + 0xb986\n"
    "\t.globl\tg_gtmenu_ascii_font_cursor_x\ng_gtmenu_ascii_font_cursor_x = s_gtmenu_jp_hi_bss + 0xb988\n"
    "\t.globl\tg_gtmenu_ascii_font_height\ng_gtmenu_ascii_font_height = s_gtmenu_jp_hi_bss + 0xb98a\n"
    "\t.globl\tg_gtmenu_jp_pulse_init_state\ng_gtmenu_jp_pulse_init_state = s_gtmenu_jp_hi_bss + 0xb98c\n"
    "\t.globl\tg_gtmenu_last_html_arc_idx\ng_gtmenu_last_html_arc_idx = s_gtmenu_jp_hi_bss + 0xb990\n"
    "\t.globl\tg_gtmenu_bg_tex_state\ng_gtmenu_bg_tex_state = s_gtmenu_jp_hi_bss + 0xb99c\n"
    "\t.globl\tg_gtmenu_bg_tex_rect\ng_gtmenu_bg_tex_rect = s_gtmenu_jp_hi_bss + 0xb9a0\n"
    "\t.globl\tg_gtmenu_bg_fade_state\ng_gtmenu_bg_fade_state = s_gtmenu_jp_hi_bss + 0xb9ac\n"
    "\t.globl\tg_gtmenu_bg_redraw_flag\ng_gtmenu_bg_redraw_flag = s_gtmenu_jp_hi_bss + 0xb9ad\n"
    "\t.globl\tg_gtmenu_cursor_render_state\ng_gtmenu_cursor_render_state = s_gtmenu_jp_hi_bss + 0xb9bc\n"
    "\t.globl\tg_gtmenu_cursor_backup_tex\ng_gtmenu_cursor_backup_tex = s_gtmenu_jp_hi_bss + 0xb9c4\n"
    "\t.globl\tg_gtmenu_cursor_backup_y\ng_gtmenu_cursor_backup_y = s_gtmenu_jp_hi_bss + 0xb9c8\n"
    "\t.globl\tg_gtmenu_cursor_saved_pos\ng_gtmenu_cursor_saved_pos = s_gtmenu_jp_hi_bss + 0xb9cc\n"
    "\t.globl\tg_gtmenu_cursor_vis_flags\ng_gtmenu_cursor_vis_flags = s_gtmenu_jp_hi_bss + 0xb9d4\n"
    "\t.globl\tg_gtmenu_cursor_visible\ng_gtmenu_cursor_visible = s_gtmenu_jp_hi_bss + 0xb9d6\n"
    "\t.globl\tg_gtmenu_input_repeat_cfg\ng_gtmenu_input_repeat_cfg = s_gtmenu_jp_hi_bss + 0xb9d8\n"
    "\t.globl\tg_gtmenu_pointer_x\ng_gtmenu_pointer_x = s_gtmenu_jp_hi_bss + 0xb9e0\n"
    "\t.globl\tg_gtmenu_pointer_y\ng_gtmenu_pointer_y = s_gtmenu_jp_hi_bss + 0xb9e2\n"
    "\t.globl\tg_gtmenu_pointer_min_x\ng_gtmenu_pointer_min_x = s_gtmenu_jp_hi_bss + 0xb9ec\n"
    "\t.globl\tg_gtmenu_pointer_min_y\ng_gtmenu_pointer_min_y = s_gtmenu_jp_hi_bss + 0xb9ee\n"
    "\t.globl\tg_gtmenu_pointer_max_x\ng_gtmenu_pointer_max_x = s_gtmenu_jp_hi_bss + 0xb9f0\n"
    "\t.globl\tg_gtmenu_pointer_max_y\ng_gtmenu_pointer_max_y = s_gtmenu_jp_hi_bss + 0xb9f2\n"
    "\t.globl\tg_gtmenu_cd_dir_sector_buf\ng_gtmenu_cd_dir_sector_buf = s_gtmenu_jp_hi_bss + 0xb9fc\n"
    "\t.globl\tg_gtmenu_cd_dir_cached_path\ng_gtmenu_cd_dir_cached_path = s_gtmenu_jp_hi_bss + 0xc1fc\n"
    "\t.globl\tg_gtmenu_pkt_pool_size\ng_gtmenu_pkt_pool_size = s_gtmenu_jp_hi_bss + 0xc27c\n"
    "\t.globl\tg_gtos_gpu_pkt_ptr\ng_gtos_gpu_pkt_ptr = s_gtmenu_jp_hi_bss + 0xc280\n"
    "\t.globl\tg_gtmenu_pkt_ptr\ng_gtmenu_pkt_ptr = g_gtos_gpu_pkt_ptr\n"
    "\t.globl\tg_gtmenu_pkt_end\ng_gtmenu_pkt_end = s_gtmenu_jp_hi_bss + 0xc284\n"
    "\t.globl\tg_gtmenu_pkt_pool_bases\ng_gtmenu_pkt_pool_bases = s_gtmenu_jp_hi_bss + 0xc28c\n"
    "\t.globl\tg_gtmenu_pkt_pool_idx\ng_gtmenu_pkt_pool_idx = s_gtmenu_jp_hi_bss + 0xc294\n"
    "\t.globl\tg_gtmenu_disp_state\ng_gtmenu_disp_state = s_gtmenu_jp_hi_bss + 0xc29c\n"
    "\t.globl\tg_gtmenu_disp_draw0_isbg\ng_gtmenu_disp_draw0_isbg = s_gtmenu_jp_hi_bss + 0xc2f3\n"
    "\t.globl\tg_gtmenu_disp_mask_state\ng_gtmenu_disp_mask_state = s_gtmenu_jp_hi_bss + 0xc39c\n"
    "\t.globl\tg_gtmenu_disp_vsync_mode\ng_gtmenu_disp_vsync_mode = s_gtmenu_jp_hi_bss + 0xc3a0\n"
    "\t.globl\tg_gtmenu_cd_read_bytes_rem\ng_gtmenu_cd_read_bytes_rem = s_gtmenu_jp_hi_bss + 0xc3a4\n"
    "\t.globl\tg_gtmenu_cd_cur_sector_lba\ng_gtmenu_cd_cur_sector_lba = s_gtmenu_jp_hi_bss + 0xc3a8\n"
    "\t.globl\tg_gtmenu_cd_read_dst_ptr\ng_gtmenu_cd_read_dst_ptr = s_gtmenu_jp_hi_bss + 0xc3ac\n"
    "\t.globl\tg_gtmenu_cd_last_cmd_param\ng_gtmenu_cd_last_cmd_param = s_gtmenu_jp_hi_bss + 0xc3b4\n"
    "\t.globl\tg_gtmenu_cd_last_cmd_code\ng_gtmenu_cd_last_cmd_code = s_gtmenu_jp_hi_bss + 0xc3b8\n"
    "\t.globl\tg_gtmenu_cd_last_status_word\ng_gtmenu_cd_last_status_word = s_gtmenu_jp_hi_bss + 0xc3bc\n"
    "\t.globl\tg_gtmenu_loop_vsync_hook\ng_gtmenu_loop_vsync_hook = s_gtmenu_jp_hi_bss + 0xc3c4\n"
    "\t.globl\tg_gtmenu_loop_vblank_count\ng_gtmenu_loop_vblank_count = s_gtmenu_jp_hi_bss + 0xc3c8\n"
    "\t.globl\tg_gtmenu_loop_hooks_ptr\ng_gtmenu_loop_hooks_ptr = s_gtmenu_jp_hi_bss + 0xc3cc\n"
    "\t.globl\tg_gtmenu_loop_frame_ticks\ng_gtmenu_loop_frame_ticks = s_gtmenu_jp_hi_bss + 0xc3d0\n"
    "\t.globl\tg_gtmenu_ot_pool\ng_gtmenu_ot_pool = s_gtmenu_jp_hi_bss + 0xc3dc\n"
    "\t.globl\tg_gtmenu_car_file_tpage_limit\ng_gtmenu_car_file_tpage_limit = s_gtmenu_jp_hi_bss + 0xc3f0\n"
    "\t.globl\tg_gtmain_car_loader_tex_limit\ng_gtmain_car_loader_tex_limit = g_gtmenu_car_file_tpage_limit\n"
    "\t.globl\tg_gtmenu_car_file_clut_limit\ng_gtmenu_car_file_clut_limit = s_gtmenu_jp_hi_bss + 0xc3f2\n"
    "\t.globl\tg_gtmain_car_loader_pal_limit\ng_gtmain_car_loader_pal_limit = g_gtmenu_car_file_clut_limit\n"
    "\t.globl\tg_gtmenu_car_file_tpages\ng_gtmenu_car_file_tpages = s_gtmenu_jp_hi_bss + 0xc3f4\n"
    "\t.globl\tg_gtmenu_car_file_arc_hdr\ng_gtmenu_car_file_arc_hdr = s_gtmenu_jp_hi_bss + 0xc3f8\n"
    "\t.globl\tg_gtmenu_car_file_path\ng_gtmenu_car_file_path = s_gtmenu_jp_hi_bss + 0xc3fc\n"
    "\t.globl\tg_gtmenu_car_file_arc_lba\ng_gtmenu_car_file_arc_lba = s_gtmenu_jp_hi_bss + 0xc400\n"
    "\t.globl\tg_gtmenu_car_file_cluts\ng_gtmenu_car_file_cluts = s_gtmenu_jp_hi_bss + 0xc404\n"
    "\t.globl\tg_gtmenu_cd_toc_entries\ng_gtmenu_cd_toc_entries = s_gtmenu_jp_hi_bss + 0xc40c\n"
    "\t.globl\tg_gtmenu_mc_bios_events\ng_gtmenu_mc_bios_events = s_gtmenu_jp_hi_bss + 0xc4dc\n"
    "\t.globl\tg_gtmenu_mc_wait_idle_cb\ng_gtmenu_mc_wait_idle_cb = s_gtmenu_jp_hi_bss + 0xc4fc\n"
    "\t.globl\tg_gtmenu_pad_dma_buf\ng_gtmenu_pad_dma_buf = s_gtmenu_jp_hi_bss + 0xc50c\n"
    "\t.globl\tg_gtmenu_pad_latched_buf\ng_gtmenu_pad_latched_buf = s_gtmenu_jp_hi_bss + 0xc58c\n"
    "\t.globl\tg_gtmenu_pad_latched_type_byte\ng_gtmenu_pad_latched_type_byte = s_gtmenu_jp_hi_bss + 0xc58d\n"
    "\t.globl\tg_gtmenu_vsync_session_frames\ng_gtmenu_vsync_session_frames = s_gtmenu_jp_hi_bss + 0xc610\n"
    "\t.globl\tg_gtmenu_vsync_tick_counter\ng_gtmenu_vsync_tick_counter = s_gtmenu_jp_hi_bss + 0xc614\n"
    "\t.globl\tg_gtmenu_pad_poll_state\ng_gtmenu_pad_poll_state = s_gtmenu_jp_hi_bss + 0xc61c\n"
    "\t.globl\t_padFuncNextPort\n_padFuncNextPort = s_gtmenu_jp_hi_bss + 0xc67c\n"
    "\t.globl\t_padFuncGetTxd\n_padFuncGetTxd = s_gtmenu_jp_hi_bss + 0xc680\n"
    "\t.globl\t_padFuncPort2Info\n_padFuncPort2Info = s_gtmenu_jp_hi_bss + 0xc684\n"
    "\t.globl\t_padFuncClrInfo\n_padFuncClrInfo = s_gtmenu_jp_hi_bss + 0xc688\n"
    "\t.globl\t_padFuncIntGun\n_padFuncIntGun = s_gtmenu_jp_hi_bss + 0xc68c\n"
    "\t.globl\t_padFuncSetGunPort\n_padFuncSetGunPort = s_gtmenu_jp_hi_bss + 0xc690\n"
    "\t.globl\t_padFuncGetGunPos\n_padFuncGetGunPos = s_gtmenu_jp_hi_bss + 0xc694\n"
    "\t.globl\t_padFuncChkEng\n_padFuncChkEng = s_gtmenu_jp_hi_bss + 0xc698\n"
    "\t.globl\t_padFuncPtr2Port\n_padFuncPtr2Port = s_gtmenu_jp_hi_bss + 0xc69c\n"
    "\t.globl\t_padFuncCurrLimit\n_padFuncCurrLimit = s_gtmenu_jp_hi_bss + 0xc6a0\n"
    "\t.globl\t_padFuncSendAuto\n_padFuncSendAuto = s_gtmenu_jp_hi_bss + 0xc6a4\n"
    "\t.globl\t__CTOR_LIST__\n__CTOR_LIST__ = s_gtmenu_jp_hi_bss + 0xc6ac\n"
    "\t.globl\t__DTOR_LIST__\n__DTOR_LIST__ = s_gtmenu_jp_hi_bss + 0xc6b8\n"
    "\t.globl\tg_system_dat_buf\ng_system_dat_buf = s_gtmenu_jp_hi_bss + 0xc6bc\n"
    "\t.globl\tcarcode_count\ncarcode_count = s_gtmenu_jp_hi_bss + 0xc6ca\n"
    "\t.globl\tcarcode_table\ncarcode_table = s_gtmenu_jp_hi_bss + 0xc6e0\n"
    "\t.globl\tg_gtmenu_sysdat_car_colors_ptr\ng_gtmenu_sysdat_car_colors_ptr = s_gtmenu_jp_hi_bss + 0xc6e4\n"
);
