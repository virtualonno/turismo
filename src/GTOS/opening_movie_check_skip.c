#include "gtos_internal.h"


#if defined(VERSION_US) || defined(VERSION_EU)
int rng_next(int);
extern int g_gtos_frame_lcg_rng_seed;
#endif


int opening_movie_check_skip(void)
{
    GtosControllerInputState *pad;

    gtos_pad_update();
    pad = (GtosControllerInputState *)read_pad0_state();
#if defined(VERSION_US) || defined(VERSION_EU)
    rng_next((int)&g_gtos_frame_lcg_rng_seed);
#endif
    if (pad->pressed & 8) {
        return 1;
    }
    return 0;
}
