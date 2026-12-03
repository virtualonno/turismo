#include "gt_crt.h"
#include "gtmenu_internal.h"

void cursor_history_clear(void)
{
    *(char *)&g_gtmenu_cursor_history_idx = 0;
    crt_memcpy((int)g_gtmenu_page_img_cache_names, 0, 0x880);
}

/* Store a page image's name and VRAM position in the next slot of the 32-slot ring. */


static void cursor_history_push(int name, int x, int y)
{
    cursor_history_set(g_gtmenu_cursor_history_idx, name, x, y);
    g_gtmenu_cursor_history_idx++;
    if (g_gtmenu_cursor_history_idx >= 32) {
        g_gtmenu_cursor_history_idx = 0;
    }
}
