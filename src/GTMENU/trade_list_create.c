#include "scroll_list.h"
#include "garage_save.h"
#include "gtmenu_internal.h"
/* Trade screen: create the page's car list widget from the primary item list. */

typedef struct {
    ScrollList *list;
} WidgetResult;

extern int g_gtmenu_trade_list_rect_lo;
extern int g_gtmenu_trade_list_rect_hi;
int item_list_primary(void);
struct ScrollListObject;
struct ScrollListRect;
struct ScrollListObject *scroll_list_create_gtmenu(struct ScrollListRect *r, int list_ptr, char price_mode);
void scroll_list_set_slot_gtmenu(int widget_ptr, int slot_index);

WidgetResult trade_list_create(int *box, int keep)
{
    WidgetResult res;
    ItemList *items;
    ScrollList *list;

    if (keep == 0) {
        g_gtmenu_trade_list_rect_lo = box[0];
        g_gtmenu_trade_list_rect_hi = box[1];
    }
    items = item_list_primary();
    list = scroll_list_create_gtmenu(box, items, 2);
    scroll_list_set_slot_gtmenu(list, 0);
    res.list = list;
    return res;
}

void trade_list_draw(int ot, struct PageWidget *element)
{
    trade_draw_list_widget(ot, element);
}

/* Trade screen: the number of cars in the garage read from the other memory card. */


int trade_garage_count(void)
{
    return ((GarageSave *)(g_gtmenu_trade_save_buf_ptr + 0x200))->count;
}
