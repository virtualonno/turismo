/* Scroll menu: records the selected row as the previous one. */
#include "ui/scroll_menu.h"
#include "../gtmain_internal.h"

int scroll_menu_sync_previous_gtmain(struct ScrollMenu *menu)
{
    unsigned char selected;

    selected = menu->selected;
    menu->previous = selected;
    return selected;
}
