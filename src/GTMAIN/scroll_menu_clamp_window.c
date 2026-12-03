#include "scroll_menu.h"
#include "gtmain_internal.h"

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
