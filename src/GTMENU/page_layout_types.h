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
    unsigned char pad_10[2];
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
    unsigned char pad_11[8];
    PageCursorPoint cur;
    PageCursorPoint saved;
    int flags;
    unsigned char pad_0[0x10];
    int link_color;
    int active_link_color;
    int visited_link_color;
    int body_text_color;
    int cur_color;
    int bg_color;
    unsigned char pad_1[0x10];
    int has_hit_rects;
    PageFontState font;
    unsigned short top;
    unsigned short bottom;
    unsigned char pad_2[0x0C];
    void *link_source;
    int *prev_node_type;
    PageLayoutCell *last_image;
    unsigned short image_right;
    unsigned short image_bottom;
    unsigned char pad_3[0x18];
    PageTexInfo tex;
    unsigned char pad_4[0x14];
    int table_cursor;
} PageLayout;

/* Cursor-anchored view of page layout state (g_gtmenu_page_cursor_state = g_gtmenu_page_layout + 8). */
typedef struct {
    unsigned short cur_x;
    unsigned short cur_y;
    unsigned char pad_5[4];
    int flags;
    unsigned char pad_6[0x10];
    int link_color;
    int active_link_color;
    int visited_link_color;
    int body_text_color;
    int cur_color;
    int bg_color;
    unsigned char pad_7[0x10];
    int has_hit_rects;
    PageFontState font;
    unsigned short top;
    short bottom;
    unsigned char pad_8[0x0C];
    void *link_source;
    int *prev_node_type;
    PageLayoutCell *last_image;
    unsigned short image_right;
    unsigned short image_bottom;
    unsigned char pad_9[0x18];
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
    unsigned char pad_12[8];
    TextExtent extent;
    unsigned char pad_13[12];
    struct TextNode *text;
    unsigned char pad_14[4];
    struct LayoutItem *next;
} LayoutItem;

typedef struct {
    unsigned short col_w;
    unsigned short row_h;
} CellSize;

typedef struct {
    unsigned char pad_15[8];
    short w;
    short h;
    unsigned char pad_16[4];
    unsigned char pad_17[2];
    short border;
    short cellpad;
    short cellspace;
    unsigned char pad_18[2];
    short cols;
    short rows;
    unsigned char pad_19[2];
    CellSize sizes[20];
    LayoutItem *items;
} LayoutTable;

typedef struct {
    unsigned char pad_20[8];
    short w;
    short h;
    unsigned char pad_21[4];
    unsigned char pad_22[2];
    short border;
    short cellpad;
    short cellspace;
    unsigned char pad_23[2];
    short cols;
    short rows;
    unsigned char pad_24[2];
    struct {
        short col_w;
        short row_h;
    } sizes[1];
} PageTableBorderLayout;

extern PageLayout g_gtmenu_page_layout;
extern MenuPageCursorState g_gtmenu_page_cursor_state;

typedef struct PageFontDimensions {
    unsigned short w;
    unsigned short h;
} PageFontDimensions;
extern PageFontDimensions g_gtmenu_page_saved_font_size;
extern PageFontDimensions g_gtmenu_page_h1_font_size;
extern PageFontDimensions g_gtmenu_page_h2_font_size;
extern PageFontDimensions g_gtmenu_page_h3_font_size;
extern PageFontDimensions g_gtmenu_page_h4_font_size;
extern PageFontDimensions g_gtmenu_page_h5_font_size;

typedef struct PadEvent {
    int type;
    int port;
    unsigned char pad_1[4];
    int buttons;
    short x;
    short y;
} PadEvent;
extern PadEvent g_gtmenu_pad_input_event;

typedef struct VramAlloc {
    unsigned short img_x;
    unsigned short img_y;
    unsigned short clut_x;
    unsigned short clut_y;
    int max_h;
} VramAlloc;
extern VramAlloc g_gtmenu_inline_img_vram_alloc;

#endif
