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
    register unsigned char current __asm__("$16") = m->selected;
    int result = SCROLL_MENU_NONE;
    unsigned short buttons;

    m->previous = current;
    buttons = keys[2];
    if (buttons & 0x9000) {
        result = SCROLL_MENU_CANCEL;
    } else {
        if (buttons & 0x6000) {
            int row = (signed char)current;
            if ((((unsigned char *)m->items)[row << 3] & 0x40) == 0) {
                result = row;
                goto done;
            }
            menu_play_sfx(6);
        }
        m->selected = menu_step_cursor(keys[2] | keys[4], (signed char)current, m->count, 16, 64, 0, m->wrap);
    }
done:
    return result;
}
