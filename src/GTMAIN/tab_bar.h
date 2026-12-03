#ifndef GTMAIN_TAB_BAR_H
#define GTMAIN_TAB_BAR_H

typedef struct {
    unsigned char flags;
    char rest[11];
} MenuItem;

typedef struct TabBarState {
    char count;
    char selected;
    char before_items_padding[6];
    MenuItem *items;
    unsigned char flags;
    char previous;
    char direction;
    char timer;
} TabBarState;

#endif
