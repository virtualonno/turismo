#ifndef GTMENU_PAGE_BACKGROUND_H
#define GTMENU_PAGE_BACKGROUND_H

#include "page_node.h"

typedef struct MenuBgFadeState {
    signed char state;
    signed char flag;
    short timer;
} MenuBgFadeState;

extern MenuBgFadeState g_gtmenu_bg_fade_state;
extern PageNode *g_gtmenu_page_pending_bg_node;

void set_page_background_image(PageNode **list, char *name);
void set_page_background_color(int color);

typedef struct {
    unsigned int mode;
    short x;
    short y;
    short w;
    short h;
} BgTexRect;

typedef struct {
    union {
        struct {
            unsigned short clut;
            unsigned short tpage;
        } s;
        struct {
            unsigned int : 16;
            unsigned int tx : 4;
            unsigned int ty : 1;
            unsigned int hi : 11;
        } bf;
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
    } u;
    BgTexRect rect;
    MenuBgFadeState fade;
} BackgroundTexture;

extern BackgroundTexture g_gtmenu_bg_tex_state;

typedef struct PagePrevDrawnNode {
    int *prev;
} PagePrevDrawnNode;
extern PagePrevDrawnNode g_gtmenu_page_prev_drawn_node;

typedef struct BgTileField {
    short value;
    short stride_pair;
} BgTileField;
extern BgTileField k_gtmenu_bg_tile_x_offsets[6];
extern BgTileField k_gtmenu_bg_tile_y_offsets[6];
extern BgTileField k_gtmenu_bg_tile_widths[6];
extern BgTileField k_gtmenu_bg_tile_heights[6];
extern BgTexRect g_gtmenu_bg_tex_rect;

struct BgImgVramPos {
    int img_pos;
    int clut_pos;
};
extern struct BgImgVramPos g_gtmenu_bg_img_vram_pos;

extern void draw_page_nodes(void *ot, PageNode **head);

#endif
