/* Draws a list widget of a menu page through its scroll list. */
#ifdef VERSION_WEST
#include "page_widget.h"

int scroll_list_render_gtmenu(int ot, int widget);

void list_menu_draw(int ot, PageWidget *widget)
{
    ScrollList *list;

    list = widget->list;
    if (list != 0 && list->type == 3) {
        scroll_list_render_gtmenu(ot, list);
    }
}
#endif
