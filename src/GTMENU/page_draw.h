#ifndef GTMENU_PAGE_DRAW_H
#define GTMENU_PAGE_DRAW_H

/* Menu page document state, page bounds and rectangles, and the page draw entry points. */

void draw_menu_page(int ot);

typedef struct {
    unsigned char lead_padding[72];
    int has_hit_rects;
    unsigned short font_w;
    unsigned short font_h;
    unsigned short font_dy;
    unsigned char after_font_metrics_padding[10];
    int font_attr;
    unsigned char tail_padding[132];
} MenuPageDocState;

extern MenuPageDocState g_gtmenu_page_doc_list;

typedef struct {
    unsigned short left;
    unsigned short right;
    unsigned short top;
    unsigned short bottom;
} PageBounds;

typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} PageRect;

typedef struct {
    unsigned short w, h, dy, attr;
} PageBodyFontConfig;

extern PageBounds g_gtmenu_page_default_bounds;
extern PageBodyFontConfig g_gtmenu_page_body_font_cfg;

void draw_page_rect(unsigned int *ot, unsigned int color, PageRect r);

#endif
