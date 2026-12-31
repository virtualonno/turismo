#include "gt_config.h"
#include "../system_dat.h"
#include "../gtos_internal.h"
#if GT_LOCALE_US
/* The machine name string for a car index. */

int machine_name(int car)
{
    return (int)(pstr_skip(GTOS_SYSTEM_DAT->car_names, car) + 1);
}
#endif
