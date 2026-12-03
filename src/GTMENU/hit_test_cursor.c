#include "gtmenu_internal.h"


int hit_test_cursor(void)
{
    int cursor_x_ptr;
    int v2;
    int v3;
    int v4;
    int v5;
    int v6;

    cursor_x_ptr = (int)(char *)&g_gtmenu_cursor_target_x;
    v2 = (int)(char *)&g_gtmenu_cursor_target_y;
    v3 = *(short *)cursor_x_ptr;
    v4 = *(short *)v2;
    page_widgets_hit_test(v3, v4);
    v5 = *(short *)cursor_x_ptr;
    v6 = *(short *)v2;
    g_gtmenu_hovered_link_cmd = page_link_hit_test(v5, v6);
    return 0;
}
