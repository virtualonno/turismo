#include "gtmenu_internal.h"

int game_day_advance(int days)
{
    int prev_day;

    prev_day = g_gtmenu_game_day;
    g_gtmenu_game_day = days + prev_day;
    return prev_day;
}
