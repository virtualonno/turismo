#include "menu_scroll.h"
#include "gtmain_internal.h"

/* Height of the visible rows in a scroll menu. */

int scroll_menu_height(const struct ScrollMenu *menu)
{
    int rows;
    int height;
    int gap;

    rows = menu->rows;
    height = menu->item_height;
    gap = menu->item_gap;
    return rows * height + (rows - 1) * gap;
}

/* Selection and confirmation from the pad in a scroll menu. */

int scroll_menu_input(struct ScrollMenu *menu, unsigned short *pad)
{
    unsigned short *keys = pad;
    struct ScrollMenu *m = menu;
    signed char current = m->selected;
    int result = SCROLL_MENU_NONE;
    unsigned short buttons;

    m->previous = current;
    buttons = keys[2];
    if (buttons & 0x9000) {
        result = SCROLL_MENU_CANCEL;
    } else {
        /* kept: break-out do-while(0) preserves single-return jump threading under GCC 2.7.2 -O1. */
        do {
            if (buttons & 0x6000) {
                if ((((unsigned char *)m->items)[current << 3] & 0x40) == 0) {
                    result = current;
                    break;
                }
                menu_play_sfx(MENU_SFX_ERROR);
            }
            current = menu_step_cursor(keys[2] | keys[4], current, m->count, 16, 64, MENU_SFX_CURSOR, m->wrap);
            m->selected = current;
        } while (0);
    }
    return result;
}
