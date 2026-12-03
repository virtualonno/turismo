/* Cursor navigation: read the current rect list's saved cursor position. */
#include "nav_rect.h"
#include "gtmenu_internal.h"


static void load_cursor_rect_pos(int *x, int *y)
{
    *x = ((NavRectList *)g_gtmenu_nav_rect_state)->x;
    *y = ((NavRectList *)g_gtmenu_nav_rect_state)->y;
}
