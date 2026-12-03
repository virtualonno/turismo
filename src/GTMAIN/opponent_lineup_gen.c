#include "gtmain_internal.h"

static void pack_opponent_entries(int *car_ids, int *colors, int count, int seed)
{
    int i;
    for (i = 0; i < count; i++) {
        g_gtmain_ai_car_packed_ids[i] = (car_ids[i] & 0x1ff) | ((colors[i] & 0x7f) << 9);
    }
    g_gtmain_race_rng_seed = seed;
}


#if defined(VERSION_US) || defined(VERSION_EU)
unsigned int timer_seed_west(void);
#endif

void generate_opponent_lineup(int candidates, int count, int mode, int color_mode)
{
    int buf1[6];
    int buf2[6];
    int rng_state[2];
    int seed;
    clear_opponent_lineup();
    seed = g_gtmain_race_rng_seed;
    if (replay_mode == 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        seed = timer_seed_west();
#else
        seed = *(volatile unsigned short *)0x1f801120;
#endif
    }
    rng_state[0] = seed;
    pick_opponent_cars(buf1, (char **)candidates, count, rng_state, mode, 0);
    pick_opponent_car_colors(buf2, buf1, count, rng_state, color_mode);
    pack_opponent_entries(buf1, buf2, count, seed);
}
