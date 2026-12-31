#include "gt_config.h"
#include "../system_dat.h"

int course_table_count(void)
{
    int count;

#if GT_LOCALE_EU
    count = GTOS_SYSTEM_DAT->car_count;
#else
    count = GTOS_SYSTEM_DAT->course_count;
#endif
    return count;
}
