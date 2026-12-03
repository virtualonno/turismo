#include "gtmenu_internal.h"

void garage_set_current_car(int garage_index)
{
    *(short *)&g_gtmenu_selected_garage_idx = garage_index;
}

int garage_get_current_car(void)
{
    int cur_car;

    cur_car = *(short *)&g_gtmenu_selected_garage_idx;
    return cur_car;
}
