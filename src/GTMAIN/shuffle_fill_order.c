#include "gtmain_internal.h"

void fill_random_order(unsigned char *order, int count)
{
    int state;
    int n = 0;
    unsigned int pick;
    int i;

    state = *(volatile unsigned short *)0x1f801120;
    while (n < count) {
        do {
            pick = (unsigned int)lcg_next(&state) % count;
            for (i = 0; i < n; i++) {
                if (order[i] == pick) {
                    break;
                }
            }
        } while (n != i);
        order[n++] = pick;
    }
}
#if !defined(VERSION_US) && !defined(VERSION_EU)

#endif
