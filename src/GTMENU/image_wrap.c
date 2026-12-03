#include "page_draw.h"
#include "page_layout_types.h"

extern MenuPageCursorState g_gtmenu_page_cursor_state;
extern PageBounds g_gtmenu_page_default_bounds;

void end_image_wrap(void)
{
    if (g_gtmenu_page_cursor_state.cur_y >= g_gtmenu_page_cursor_state.f72) {
        if (g_gtmenu_page_cursor_state.flags & 0xc0) {
            g_gtmenu_page_cursor_state.flags &= ~0xc0;
            g_gtmenu_page_cursor_state.font.left = g_gtmenu_page_default_bounds.left;
            g_gtmenu_page_cursor_state.font.right = g_gtmenu_page_default_bounds.right;
        }
    }
}
