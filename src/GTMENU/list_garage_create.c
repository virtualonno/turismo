#include "page_widget.h"
#include "gtmenu_internal.h"

int garage_get_current_car(void);
int item_list_primary(void);
struct ScrollListObject *scroll_list_create_gtmenu(struct ScrollListRect *r, int list_ptr, char price_mode);
void scroll_list_set_slot_gtmenu(int, int);
void scroll_list_activate_gtmenu(int);
void scroll_list_restore_selected(void);
void scroll_list_set_selected(int, int);

int *list_garage_create(int *res, int element)
{
    struct { int a, b; } zeroed;
    int cur_car;
    int list;
    int obj;

    cur_car = garage_get_current_car();
    zeroed.b = 0;
    zeroed.a = 0;
    list = item_list_primary();
    obj = scroll_list_create_gtmenu(element, list, 0);
    if (obj == 0) {
        *res = 0;
    } else {
        scroll_list_set_slot_gtmenu(obj, 0);
        if (((ScrollList *)obj)->items->head != 0) {
            scroll_list_activate_gtmenu(2);
            if (g_gtmenu_prev_page_id == 661) {
                scroll_list_restore_selected();
                *res = obj;
                return res;
            }
            if (cur_car >= 0) {
                scroll_list_set_selected(0, cur_car);
            }
        }
        *res = obj;
    }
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
