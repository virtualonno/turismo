#include "gtmain_internal.h"

extern short g_gtmain_sysdat_car_count;

int car_count(void)
{
    int count;

    count = g_gtmain_sysdat_car_count;
    return count;
}
