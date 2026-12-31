#include "gt_config.h"
#if GT_LOCALE_WEST
int rng_next(int seed_ptr)
{
    int seed;
    int next_seed;

    seed = *(int *)seed_ptr;
    next_seed = seed + (seed << 4) + 0x11;
    *(int *)seed_ptr = next_seed;
    return next_seed;
}
#endif
