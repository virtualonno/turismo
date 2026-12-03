/* Adds the LIST_TRADE widget for an area and stores value in the list head's widget. */
#include "page_widget.h"

extern const char g_menu_key_3[];
extern PageWidgetList g_gtmenu_widget_list;
int page_widget_type_from_name(char *name);
void page_widgets_append(int widget_type, int widget_box);

static void page_widgets_add_trade(ScrollList *value, int area)
{
    int type;

    type = page_widget_type_from_name((int)g_menu_key_3);
    page_widgets_append(type, area);
    g_gtmenu_widget_list.head->list = value;
}
