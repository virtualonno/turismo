/* Draws a list widget of a menu page through its scroll list. */
#include "gt_config.h"
#if GT_LOCALE_WEST
#include "../page_widget.h"

void scroll_list_render_gtmenu(int ot, int widget);

void list_menu_draw(int ot, PageWidget *widget)
{
    ScrollList *list;

    list = widget->list;
    if (list != 0 && list->type == 3) {
        scroll_list_render_gtmenu(ot, list);
    }
}
#endif
