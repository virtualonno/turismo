#include "page_widget.h"
#include "gtmenu_internal.h"

void shop_build_car_list(char maker, char list_type);

void dealer_list_prepare(int maker, int list_type)
{
    shop_build_car_list(maker, list_type);
}

/* A dealer page's scroll list widget: the list of the primary items, its first slot selected,
   and the last selection restored when returning from page 661. */

int item_list_primary(void);
struct ScrollListObject *scroll_list_create_gtmenu(struct ScrollListRect *r, int list_ptr, char price_mode);
void scroll_list_set_slot_gtmenu(int widget_ptr, int slot_index);
void scroll_list_activate_gtmenu(int);
void scroll_list_restore_selected(void);

typedef struct {
    ScrollList *list;
} CreatedList;

CreatedList dealer_list_create(PageWidget *widget)
{
    /* preserves original stack frame layout and zero-init stores */
    struct { int a, b; } zeroed;
    CreatedList result;
    ScrollList *list;

    zeroed.b = 0;
    zeroed.a = 0;
    list = (ScrollList *)scroll_list_create_gtmenu((struct ScrollListRect *)widget, item_list_primary(), 1);
    if (list == 0) {
        result.list = 0;
        return result;
    }
    scroll_list_set_slot_gtmenu(list, 0);
    if (list->items->head != 0) {
        scroll_list_activate_gtmenu(2);
        if (g_gtmenu_prev_page_id == 661) {
            scroll_list_restore_selected();
        }
    }
    result.list = list;
    return result;
}
