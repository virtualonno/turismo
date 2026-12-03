#include "gtmenu_internal.h"

void game_day_set(int day)
{
    g_gtmenu_game_day = day;
}

int game_day_get(void)
{
    return g_gtmenu_game_day;
}

int game_day_advance(int days)
{
    int prev_day;

    prev_day = g_gtmenu_game_day;
    g_gtmenu_game_day = days + prev_day;
    return prev_day;
}

int used_car_cycle_index(void)
{
    int day;

    day = game_day_get();
    return day % 0x258 / 0xa;
}
