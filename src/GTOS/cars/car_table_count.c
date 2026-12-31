#include "gt_config.h"
#include "../system_dat.h"
#if !GT_LOCALE_EU

int car_table_count(void)
{
    int count;

    count = GTOS_SYSTEM_DAT->car_count;
    return count;
}
#endif

#if !GT_LOCALE_EU

void *car_code_string(int index)
{
    int off = index * 6 + 32;
    return GTOS_SYSTEM_DAT->car_codes + off;
}
#endif
