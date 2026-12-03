/* Page image cache: the slot holding the image called name, its VRAM position stored through pos;
   -1 when no slot holds it. */
#include "gt_crt.h"
#include "gtmenu_internal.h"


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
