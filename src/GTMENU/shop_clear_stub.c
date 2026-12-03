#include "gtmenu_internal.h"

static void shop_clear_stub_list(void)
{
    shop_lists_clear();
    car_list_noop();
}

void shop_build_trade_list(void)
{
    shop_lists_clear();
    car_list_add_trade_garage();
}
