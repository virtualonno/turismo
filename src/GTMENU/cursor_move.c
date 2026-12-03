#include "gtmenu_internal.h"

struct MenuNavRect {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
};

void cursor_move_to_rect(int idx)
{
    struct MenuNavRect *r;

    g_gtmenu_cursor_gliding = 1;
    g_gtmenu_cursor_focused_idx = idx;
    r = &g_gtmenu_nav_rects[idx];
    g_gtmenu_cursor_target_x = r->x + (r->w >> 1);
    g_gtmenu_cursor_target_y = r->y + (r->h >> 1);
}
