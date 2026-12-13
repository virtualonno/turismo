#ifndef GTMENU_PAGE_LAYOUT_TYPES_H
#define GTMENU_PAGE_LAYOUT_TYPES_H

#include "gtmenu_internal.h"

/* 4-byte-aligned 2D cursor coordinate / dimension pair on a menu page. */
struct PageCursorPoint {
    unsigned short x;
    unsigned short y;
} __attribute__((aligned(4)));

typedef struct PageCursorPoint PageCursorPoint;

/* Packed 2D text extent returned by page text measurement routines. */
typedef union TextExtent {
    int raw;
    struct {
        unsigned short width;
        unsigned short height;
    } s;
} TextExtent;

/* Menu page HTML-style font metrics and current line margins. */
typedef struct {
    short w;
    unsigned short h;
    unsigned short dy;
    unsigned short after_dy_padding;
    short left;
    short right;
} PageFontState;

/* Texture page and CLUT packing state for inline page images. */
typedef struct {
    union {
        struct {
            unsigned int clut_x : 6;
            unsigned int clut_y : 9;
            unsigned int clut_pad : 1;
            unsigned int tp_x : 4;
            unsigned int tp_y : 1;
            unsigned int abr : 2;
            unsigned int tp : 2;
            unsigned int tp_pad : 7;
        } b;
        struct {
            unsigned short clut;
            unsigned short tpage;
        } r;
    } u;
    short tu;
    short tv;
} PageTexInfo;

/* Full page layout state (g_gtmenu_page_layout). */
typedef struct {
    int lead_padding[2];
    PageCursorPoint cur;
    PageCursorPoint saved;
    int flags;
    unsigned char after_flags_padding[0x10];
    int link_color;
    int active_link_color;
    int visited_link_color;
    int body_text_color;
    int cur_color;
    int bg_color;
    unsigned char pad_3c[0x10];
    int has_hit_rects;
    PageFontState font;
    unsigned short top;
    unsigned short bottom;
    unsigned char after_bottom_padding[0x0C];
    void *link_source;
    int *prev_node_type;
    PageLayoutCell *last_image;
    unsigned short image_right;
    unsigned short image_bottom;
    unsigned char pad7C[0x18];
    PageTexInfo tex;
    unsigned char pad9C[0x14];
    int table_cursor;
} PageLayout;

/* Cursor-anchored view of page layout state (g_gtmenu_page_cursor_state = g_gtmenu_page_layout + 8). */
typedef struct {
    unsigned short cur_x;
    unsigned short cur_y;
    unsigned char before_flags_padding[4];
    int flags;
    unsigned char pad_0c[0x10];
    int link_color;
    int active_link_color;
    int visited_link_color;
    int body_text_color;
    int cur_color;
    int bg_color;
    unsigned char pad_34[0x10];
    int has_hit_rects;
    PageFontState font;
    unsigned short top;
    short bottom;
    unsigned char after_bottom_padding[0x0C];
    void *link_source;
    int *prev_node_type;
    PageLayoutCell *last_image;
    unsigned short image_right;
    unsigned short image_bottom;
    unsigned char before_tex_padding[0x18];
    PageTexInfo tex;
} MenuPageCursorState;

/* Inline TIM image node inside a parsed menu page. */
typedef struct {
    int type;
    int flags;
    short w;
    short h;
    char name[1];
} ImgNode;

/* Raw PS1 SPRT GPU packet used by page image and background drawers. */
typedef struct {
    unsigned char ot_link[3];
    unsigned char len;
    unsigned int code;
    short x0;
    short y0;
    unsigned char u;
    unsigned char v;
    unsigned short clut;
    short w;
    short h;
} SprtPrim;

/* Raw PS1 DR_TPAGE GPU packet used by page image and background drawers. */
typedef struct {
    unsigned char ot_addr[3];
    unsigned char len;
    unsigned int code;
} TpagePrim;

struct PageLinkRectBounds {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
};

struct PageLinkSource {
    char *base;
};

typedef struct {
    unsigned short x;
    unsigned short y;
    short w;
    short h;
} PageLinkUnderlineRect;

struct TextNode;

typedef struct LayoutItem {
    int lead_padding[2];
    TextExtent extent;
    int padC[3];
    struct TextNode *text;
    int pad1C;
    struct LayoutItem *next;
} LayoutItem;

typedef struct {
    unsigned short col_w;
    unsigned short row_h;
} CellSize;

typedef struct {
    int lead_padding[2];
    short w;
    short h;
    int padC;
    short before_border_padding;
    short border;
    short cellpad;
    short cellspace;
    short before_cols_padding;
    short cols;
    short rows;
    short pad1E;
    CellSize sizes[20];
    LayoutItem *items;
} LayoutTable;

typedef struct {
    int lead_padding[2];
    short w;
    short h;
    int padC;
    short before_border_padding;
    short border;
    short cellpad;
    short cellspace;
    short before_cols_padding;
    short cols;
    short rows;
    short pad1E;
    struct {
        short col_w;
        short row_h;
    } sizes[1];
} PageTableBorderLayout;

#endif
