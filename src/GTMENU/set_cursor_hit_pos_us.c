/* Move the menu pointer and hit-test it against the page's navigation boxes. */
#include "gt_config.h"
#include "gtmenu_internal.h"
#if GT_LOCALE_US
int cursor_hit_test_rects(int x, int y);

int move_cursor_pos_us(short x, short y)
{
    g_gtmenu_pointer_x = x;
    g_gtmenu_pointer_y = y;
    return cursor_hit_test_rects(x, y);
}
#endif
