#ifndef GTMENU_NAV_RECT_H
#define GTMENU_NAV_RECT_H

#include "menu/menu_decls.h"

/* Cursor navigation: a list of 50 8-byte rects the cursor moves between,
 * and the cursor position saved with it (offsets 404 and 406). */
typedef PageRect NavRect;

typedef struct {
    int count;
    NavRect rects[50];
    short x;
    short y;
} NavRectList;

/* g_gtmenu_nav_rect_state: the list in use, and the default list it starts as. */
typedef struct {
    NavRectList *cur;
    NavRectList def;
} NavRectState;

#endif
