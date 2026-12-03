#include "item_list.h"
#include "gtmenu_internal.h"

void shop_lists_clear(void)
{
    item_list_clear((ItemList *)g_gtmenu_car_list_primary);
    item_list_clear((ItemList *)g_gtmenu_car_list_secondary);
}

static void shop_lists_reset(void)
{
    shop_lists_clear();
}
