#ifndef GTMENU_PAGE_BACKGROUND_H
#define GTMENU_PAGE_BACKGROUND_H

#include "page_node.h"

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
            unsigned int pad : 16;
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
    signed char fade_state;
    signed char fade_flag;
    short fade_timer;
} BackgroundTexture;

extern BackgroundTexture g_gtmenu_bg_tex_state;

#endif
