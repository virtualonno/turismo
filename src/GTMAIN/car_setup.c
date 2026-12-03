#include "gt_crt.h"
#include "gtmain_internal.h"
#include "race_entry.h"
#include "game_mode.h"

extern unsigned short k_gtmain_car_vram_tex_slots[];
extern unsigned short k_gtmain_car_vram_clut_coords[];

void setup_car_entries(void)
{
    crt_memset((int)g_gtmain_race_entries, 0, 0x1c8);
    setup_opponent_race_entries();
    switch (g_gtmain_active_event_kind) {
    case GAME_MODE_2P_BATTLE:
        setup_player_race_entry(0);
        setup_player_race_entry(1);
        break;
    case GAME_MODE_TIME_TRIAL:
        setup_player_race_entry(0);
        setup_ghost_race_entry();
        break;
    default:
        shift_opponent_grid_slots(g_gtmain_player_car_slot_meta[0]);
        setup_player_race_entry(0);
        break;
    }
    set_car_loader(get_car_file(), k_gtmain_car_vram_tex_slots, k_gtmain_car_vram_clut_coords, 6, 0xe);
}
