#include "gtmain_internal.h"

extern unsigned char *g_gtmain_sysdat_car_codes;

void *car_code_by_index(int car_idx)
{
    int off = car_idx * 6 + 32;
    return g_gtmain_sysdat_car_codes + off;
}
