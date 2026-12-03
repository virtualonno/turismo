#include "gt_crt.h"
#include "gtmenu_internal.h"

/* Page image cache: record an image's name and VRAM position (x | y << 16) in a slot of the
   32-slot table; a slot is 68 bytes, the name's 64 then the position at the vram label. */

void cursor_history_set(int slot, int name, int x, int y)
{
    int offset;

    offset = slot * 68;
    crt_strcpy(offset + (int)g_gtmenu_page_img_cache_names, name);
    *(int *)((int)&g_gtmenu_page_img_cache_vram + offset) = x | y << 16;
}

/* Page image cache: the slot holding the image called name, its VRAM position stored through pos;
   -1 when no slot holds it. */

static int cursor_history_find(int *pos, int name)
{
    int found;
    int slot;
    int offset;

    found = -1;
    slot = 0;
    /* explicit loop-break header preserves GCC 2.7.2 slot loop branch layout */
    for (;;) {
        if (slot < 32) {
            offset = slot * 68;
            if (strcmp(g_gtmenu_page_img_cache_names + offset, name) == 0) {
                found = slot;
                *pos = *(int *)((char *)&g_gtmenu_page_img_cache_vram + offset);
            }
            slot++;
            if (found < 0) {
                continue;
            }
        }
        break;
    }
    return found;
}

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
