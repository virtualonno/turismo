/* Fills order[] with 0..count-1 in random order. */
#include "gt_config.h"
#if GT_LOCALE_WEST
unsigned int timer_seed_west(void);
int lcg_next(int *seed);

void fill_random_order(unsigned char *order, int count)
{
    unsigned int seed[1];
    int i;

    seed[0] = timer_seed_west();
    for (i = 0; i < count; i++) {
        unsigned int v;
        int j;
        do {
            v = lcg_next((int *)seed) % (unsigned int)count;
            for (j = 0; j < i; j++) {
                if (order[j] == v) {
                    break;
                }
            }
        } while (i != j);
        order[i] = v;
    }
}
#endif
