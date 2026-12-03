#include "gtos_internal.h"


void carcade_queue_player_load(int bank)
{
    int maker;

    maker = *(char *)((int)&g_gtos_menu_cmd_maker_p1 + bank);
    *(char *)((int)&g_gtos_carcade_bank_status + bank) = 1;
    carcade_prepare_maker_slots(maker, bank);
}
