#include "gtmain_internal.h"

extern struct RaceEntryRecord g_gtmain_race_entries[6];

void shift_opponent_grid_slots(int player_slot)
{
    struct RaceEntryRecord *base = g_gtmain_race_entries;
    int i;
    for (i = 1; i < 6; i++) {
        if (base[i].f3 >= player_slot) {
            base[i].f3++;
        }
    }
}
