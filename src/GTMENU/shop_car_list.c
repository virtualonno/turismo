/* Shop lists: clear them, then fill the car list for a maker and list type. */
#include "gtmenu_internal.h"

void shop_build_car_list(char maker, char list_type)
{
    shop_lists_clear();
    car_list_populate(maker, list_type);
}
