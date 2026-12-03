#include "screen_rect.h"
#include "gtmenu_internal.h"

extern char g_gtmenu_scroll_list_focused;

int scroll_list_deactivate(void)
{
    int prev_handler;

    prev_handler = g_gtmenu_scroll_list_prev_handler;
    *(char *)&g_gtmenu_scroll_list_focused = 0;
    g_gtmenu_active_event_handler = prev_handler;
    return prev_handler;
}

void *draw_line_f2(unsigned int *ot, unsigned int *coords, unsigned int color);

void scroll_list_draw_divider(int ot, short x, short y, short w, short h)
{
    ScreenRect r;
    ScreenRect line_rect;
    short x1 = x + w;

    line_rect.x0 = x;
    line_rect.x1 = x1;
    line_rect.y0 = y + h;
    line_rect.y1 = y + h;
    r = line_rect;
    draw_line_f2(ot, &r, 0x00606060);
}
