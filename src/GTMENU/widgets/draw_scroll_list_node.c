/* Draws a scroll-list widget of a menu page. */
#include "../page_widget.h"
#include "../gtmenu_internal.h"

void draw_scroll_list_node(int ot, PageWidget *widget)
{
    ScrollList *list;

    list = widget->list;
    if (list != 0 && list->type == 3) {
        scroll_list_render_gtmenu(ot, list);
    }
}
