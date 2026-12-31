#include "../gtmain_internal.h"
#include "../gtmain_data_externs.h"


int car_count(void)
{
    int count;

    count = g_gtmain_sysdat_car_count;
    return count;
}
