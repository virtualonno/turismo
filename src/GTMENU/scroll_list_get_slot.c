#include "gtmenu_internal.h"
#include "scroll_list.h"

int scroll_list_get_slot(int use_secondary)
{
    int slot_ptr;

    if (use_secondary != 0) {
        slot_ptr = g_gtmenu_scroll_list_secondary;
    } else {
        slot_ptr = g_gtmenu_scroll_list_primary;
    }
    return slot_ptr;
}

/* Set the selected row of the page's first or second scroll list. */


void scroll_list_set_selected(int secondary, int sel)
{
    ScrollList *list;

    if (secondary == 0) {
        list = (ScrollList *)g_gtmenu_scroll_list_primary;
    } else {
        list = (ScrollList *)g_gtmenu_scroll_list_secondary;
    }
    list->sel = sel;
}

/* Give the page's first scroll list back the selected row saved when it was left. */

extern short g_gtmenu_scroll_list_saved_sel;

void scroll_list_restore_selected(void)
{
    ((ScrollList *)g_gtmenu_scroll_list_primary)->sel = g_gtmenu_scroll_list_saved_sel;
}
