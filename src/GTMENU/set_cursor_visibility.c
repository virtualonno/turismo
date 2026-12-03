/* Set the menu cursor's first two state bytes, each to whether its argument is non-zero. */
#include "gtmenu_internal.h"

void set_cursor_visibility(int flag1, int flag0)
{
    g_gtmenu_cursor_vis_flags[1] = flag1 != 0;
    g_gtmenu_cursor_vis_flags[0] = flag0 != 0;
}
