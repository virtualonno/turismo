#include "gtos_internal.h"

extern unsigned char g_gtos_arcade_car_spec_stats_base[];

void machine_init_maker_stats(unsigned char *dst, int maker)
{
    int i = 0;
    unsigned char *q = dst + 3;
    unsigned char *src = &g_gtos_arcade_car_spec_stats_base[maker * 40];
    do {
        *dst = 0;
        q[-2] = src[-2];
        dst += 4;
        q[-1] = src[-1];
        i++;
        q[0] = src[0];
        src += 10;
        q += 4;
    } while (i < 4);
}
