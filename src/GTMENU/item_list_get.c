#include "item_list.h"
#include "car_list.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"
/* A car list's node by position: copied to g_gtmenu_car_list_item_copy, which is returned (0 when the list is shorter). */


int item_list_get_node(ItemList *list, int index)
{
    ItemNode *node;
    int i;

    for (node = list->head, i = 0; node != 0; node = node->next, i++) {
        if (i == index) {
            crt_memcpy(g_gtmenu_car_list_item_copy, node, sizeof(CarListItem));
            return (int)g_gtmenu_car_list_item_copy;
        }
    }
    return 0;
}

static int item_list_selected_buf(void)
{
    return (int)g_gtmenu_car_list_item_copy;
}

int item_list_primary(void)
{
    return (int)g_gtmenu_car_list_primary;
}

static int item_list_secondary(void)
{
    return (int)g_gtmenu_car_list_secondary;
}
