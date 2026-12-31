/* Draws a list widget of a menu page through its scroll list. */
#include "../page_widget.h"
#include "../gtmenu_internal.h"

void dealer_list_draw(int ot, PageWidget *widget)
{
    ScrollList *list;

    list = widget->list;
    if (list != 0 && list->type == 3) {
        scroll_list_render_gtmenu(ot, list);
    }
}
