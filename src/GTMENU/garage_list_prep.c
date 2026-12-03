#include "page_widget.h"
#include "gtmenu_internal.h"

void garage_catalog_prepare(int maker, int list_type)
{
    shop_build_car_list(maker, list_type);
}

int garage_get_current_car(void);
int item_list_primary(void);
struct ScrollListObject *scroll_list_create_gtmenu(struct ScrollListRect *r, int list_ptr, char price_mode);
void scroll_list_set_slot_gtmenu(int widget_ptr, int slot_index);
void scroll_list_activate_gtmenu(int input_mode);
void scroll_list_restore_selected(void);
void scroll_list_set_selected(int secondary, int sel);

CreatedList list_garage_create(PageWidget *element)
{
    struct { int a, b; } zeroed;
    CreatedList res;
    int cur_car;
    int list;
    ScrollList *obj;

    cur_car = garage_get_current_car();
    zeroed.b = 0;
    zeroed.a = 0;
    list = item_list_primary();
    obj = (ScrollList *)scroll_list_create_gtmenu((struct ScrollListRect *)element, list, 0);
    if (obj == 0) {
        res.list = 0;
        return res;
    }
    scroll_list_set_slot_gtmenu((int)obj, 0);
    if (obj->items->head != 0) {
        scroll_list_activate_gtmenu(2);
        if (g_gtmenu_prev_page_id == 661) {
            scroll_list_restore_selected();
            res.list = obj;
            return res;
        }
        if (cur_car >= 0) {
            scroll_list_set_selected(0, cur_car);
        }
    }
    res.list = obj;
    return res;
}

void list_garage_draw(int ot, PageWidget *element)
{
    ScrollList *obj;

    obj = element->list;
    if (obj != 0 && obj->type == 3) {
        scroll_list_render_gtmenu(ot, obj);
    }
}
