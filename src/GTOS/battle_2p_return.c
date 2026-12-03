#include <sys/types.h>
#include <stdio.h>
#include "gtos_internal.h"
extern signed char g_gtos_2p_car_selected_p1;
extern signed char g_gtos_2p_car_selected_p2;

int battle_2p_return(void)
{
    printf("2p ret ok\n");
    carcade_cancel_all_loads();
    carcade_queue_player_load(0);
    carcade_queue_player_load(1);
    carcade_select_car_slot(g_gtos_2p_car_selected_p1, 0);
    carcade_select_car_slot(g_gtos_2p_car_selected_p2, 1);
    return 0;
}
