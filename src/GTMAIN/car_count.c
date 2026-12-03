#include "gtmain_internal.h"

extern int g_gtmain_sysdat_car_count;

int car_count(void)
{
    int count;

    count = *(short *)&g_gtmain_sysdat_car_count;
    return count;
}
