#include "race_entry.h"

struct PlayerCarRecordView {
    unsigned short f0;
    unsigned char pad[94];
};
extern char g_gtmain_player_car_records[];
extern short g_gtmain_player_car_ids[];
extern signed char g_gtmain_player_car_slot_meta[];
void setup_player_race_entry(int player_idx)
{
    unsigned short f0 = ((struct PlayerCarRecordView *)g_gtmain_player_car_records)[player_idx].f0;
    struct RaceEntry *dst = &g_gtmain_race_entries[player_idx];
    int id = g_gtmain_player_car_ids[player_idx];
    int b = g_gtmain_player_car_slot_meta[player_idx * 3];
    dst->id = id;
    dst->color = f0 >> 12;
    dst->grid_slot = b;
}
