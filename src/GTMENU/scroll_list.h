#ifndef GTMENU_SCROLL_LIST_H
#define GTMENU_SCROLL_LIST_H

#include "item_list.h"

/* A scrolling list box on a menu page (type 3): its box, its items and the selected row.
 * draw, when set, replaces the default list drawing. */
typedef struct ScrollList {
    int type;
    short x;
    short y;
    short w;
    short h;
    int (*draw)();
    ItemList *items;
    short sel;
    short scroll_y;
} ScrollList;

struct ScrollListRect {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} __attribute__((aligned(4)));

struct ScrollListObject {
    int type;
    struct ScrollListRect r;
    int draw_callback;
    int list_ptr;
    short selection;
    unsigned short scroll_y;
};

#endif
