#include "page_widget.h"

void parts_shop_noop(void)
{
}

int item_list_primary(void);
struct ScrollListObject;
struct ScrollListRect;
struct ScrollListObject *scroll_list_create_gtmenu(struct ScrollListRect *r, int list_ptr, char price_mode);
void scroll_list_set_slot_gtmenu(int widget_ptr, int slot_index);

CreatedList create_parts_scroll_list(PageWidget *bounds)
{
    int pad[2];
    CreatedList out;
    ScrollList *p;

    pad[1] = 0;
    pad[0] = 0;
    p = (ScrollList *)scroll_list_create_gtmenu((struct ScrollListRect *)bounds, item_list_primary(), 1);
    if (p == 0) {
        out.list = 0;
        return out;
    }
    scroll_list_set_slot_gtmenu((int)p, 0);
    out.list = p;
    return out;
}
