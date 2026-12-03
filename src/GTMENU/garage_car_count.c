#include "gtmenu_internal.h"

int garage_car_count(void)
{
    int count;

    count = *(short *)&g_gtmenu_garage_car_count;
    return count;
}

static void garage_set_car_count(int count)
{
    *(short *)&g_gtmenu_garage_car_count = count;
}

extern char g_gtmenu_garage_cars[];

void *garage_get_car(int slot_index)
{
    char *base = g_gtmenu_garage_cars;

    if (slot_index < 0) {
        return 0;
    }
    return base + slot_index * 96;
}

extern int g_gtmenu_garage_car_prices[];

int garage_get_car_price(int car_index)
{
    int *base = g_gtmenu_garage_car_prices;

    if (car_index < 0) {
        return 0;
    }
    return base[car_index];
}
