#include "nav_rect.h"
#include "cursor_snap.h"

extern int g_gtmenu_cursor_gliding;
extern int g_gtmenu_cursor_target_y;
extern int g_gtmenu_cursor_cur_x;
extern int g_gtmenu_cursor_cur_y;
extern int g_gtmenu_cursor_focused_idx;
extern NavRect *g_gtmenu_nav_rects;
extern int g_gtmenu_cursor_target_x;

void cursor_snap_to_rect(int idx)
{
    int cx, cy;
    g_gtmenu_cursor_focused_idx = idx;
    cx = g_gtmenu_nav_rects[idx].x + (g_gtmenu_nav_rects[idx].w >> 1);
    g_gtmenu_cursor_gliding = 0;
    g_gtmenu_cursor_cur_x = cx;
    g_gtmenu_cursor_target_x = cx;
    cy = g_gtmenu_nav_rects[idx].y + (g_gtmenu_nav_rects[idx].h >> 1);
    g_gtmenu_cursor_cur_y = cy;
    g_gtmenu_cursor_target_y = cy;
}
