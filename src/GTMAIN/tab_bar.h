#ifndef GTMAIN_TAB_BAR_H
#define GTMAIN_TAB_BAR_H

#include "menu_list_item.h"

typedef struct TabBarState {
    char count;
    char selected;
    char before_items_padding[6];
    MenuListItem *items;
    unsigned char flags;
    char previous;
    char direction;
    char timer;
} TabBarState;

#endif
