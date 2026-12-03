#include "gtmenu_internal.h"

int used_car_cycle_index(void)
{
    int day;

    day = game_day_get();
    return day % 0x258 / 0xa;
}
