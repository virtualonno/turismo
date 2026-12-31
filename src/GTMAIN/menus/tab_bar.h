#ifndef GTMAIN_TAB_BAR_H
#define GTMAIN_TAB_BAR_H

#include "ui/ui_decls.h"

typedef struct TabBarState {
    char count;
    char selected;
    char pad_0[6];
    MenuListItem *items;
    unsigned char flags;
    char previous;
    char direction;
    char timer;
} TabBarState;

#endif
