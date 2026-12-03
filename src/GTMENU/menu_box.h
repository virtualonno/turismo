#ifndef GTMENU_MENU_BOX_H
#define GTMENU_MENU_BOX_H

/* A screen box by its corners. */
typedef struct MenuBounds {
    short left, top, right, bottom;
} __attribute__((aligned(4))) MenuBounds;

#endif
