#include "scroll_menu.h"

/* Menu layout lookup: an item's y and alpha in a layout list ended by a
   negative index. */
int menu_layout_find(ScrollMenuLayout *layout, int item, int *alpha)
{
    int i = 0;
    while (layout->idx[i] >= 0) {
        if (item == layout->idx[i]) {
            *alpha = layout->alpha[i];
            return layout->y[i];
        }
        i++;
    }
    return -256;
}
