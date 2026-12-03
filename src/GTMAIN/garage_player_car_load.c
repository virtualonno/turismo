#include "record_store.h"
#include "gt_crt.h"
#include "gtmain_internal.h"


void load_garage_player_car(int player_slot, int garage_idx, int param)
{
    crt_memcpy(g_gtmain_player_car_records + player_slot * 96, g_gtmain_garage_record_store.records + garage_idx * 96, 96);
    resolve_car_model_id(player_slot, param);
}
