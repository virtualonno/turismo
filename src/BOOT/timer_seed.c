#if defined(VERSION_US) || defined(VERSION_EU)
#include "psx_hw.h"

unsigned int timer_seed_west(void)
{
    volatile unsigned short *cnt = (volatile unsigned short *)RCNT2_COUNT_ADDR;
    unsigned int v = *cnt;

    v ^= *cnt << 6;
    v ^= *cnt << 12;
    v ^= *cnt << 18;
    return v;
}
#endif
