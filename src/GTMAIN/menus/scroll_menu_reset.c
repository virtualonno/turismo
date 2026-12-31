#include "../menu_scroll.h"
#include "ui/scroll_menu.h"
#include "../gtmain_internal.h"

/* Puts a scroll menu back on its first row with no scroll under way. */

void scroll_menu_reset_gtmain(struct ScrollMenu *menu)
{
    menu->selected = SCROLL_MENU_FIRST;
    menu->previous = 0;
    menu->scroll_direction = 0;
}

void scroll_menu_clamp_window(struct ScrollMenu *menu)
{
    int vis = menu->rows;
    int cur = menu->selected;
    int total = menu->count;
    int half = vis >> 1;
    int rem = vis - half;

    if (cur - half < 0) {
        cur = half;
    }
    if (cur + rem >= total) {
        cur = total - rem;
    }
    if (cur >= total) {
        cur = total - 1;
    }
    if (cur < 0) {
        cur = 0;
    }
    menu->selected = cur;
}

/* Scroll menu: selects an item, clamped to the menu, remembering the previous selection. */

void scroll_menu_set_selected(struct ScrollMenu *menu, int selected)
{
    menu->previous = menu->selected;
    if (selected < 0) {
        selected = 0;
    }
    if (selected >= menu->count) {
        selected = menu->count - 1;
    }
    menu->selected = selected;
}
