#ifndef GTMENU_MENU_BROWSER_CONFIG_H
#define GTMENU_MENU_BROWSER_CONFIG_H

typedef struct {
    int cursor_settle_frames;
    unsigned short ot_len;
    short pad_06;
    int prim_buf_size;
    int pad_0c;
    unsigned short screen_w;
    unsigned short screen_h;
    unsigned short viewport_w;
    unsigned short viewport_h;
    unsigned short page_left;
    unsigned short page_right;
    unsigned short page_top;
    unsigned short page_bottom;
    unsigned short body_font_w;
    unsigned short body_font_h;
    unsigned short body_font_dy;
    unsigned short body_font_attr;
    unsigned short h1_font_w;
    unsigned short h1_font_h;
    unsigned short h2_font_w;
    unsigned short h2_font_h;
    unsigned short h3_font_w;
    unsigned short h3_font_h;
    unsigned short h4_font_w;
    unsigned short h4_font_h;
    unsigned short h5_font_w;
    unsigned short h5_font_h;
    short hr_height;
    short table_border;
    short cell_padding;
    short cell_spacing;
    unsigned short cursor_area_w;
    unsigned short cursor_area_h;
    short f48;
    short f4A;
    short f4C;
    short f4E;
    short f50;
    short f52;
    unsigned char before_vram_rect_padding[20];
    unsigned short bg_image_x;
    unsigned short bg_image_y;
    unsigned short bg_clut_x;
    unsigned short bg_clut_y;
    unsigned short inline_image_x;
    unsigned short inline_image_y;
    unsigned short inline_clut_x;
    unsigned short inline_clut_y;
    int inline_max_h;
    unsigned short glyph_cache_x;
    unsigned short glyph_cache_y;
    unsigned short glyph_clut_x;
    unsigned short glyph_clut_y;
    unsigned char before_region_padding[8];
    short f8C;
    short f8E;
    short f90;
    short f92;
    char strs[16][24];
} MenuBrowserConfig;

extern MenuBrowserConfig g_gtmenu_browser_config;

#endif
