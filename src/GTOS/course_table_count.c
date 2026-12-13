#include "system_dat.h"

int course_table_count(void)
{
    int count;

#ifdef VERSION_EU
    count = GTOS_SYSTEM_DAT->car_count;
#else
    count = GTOS_SYSTEM_DAT->course_count;
#endif
    return count;
}
