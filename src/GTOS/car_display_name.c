#include "gt_config.h"
#include "system_dat.h"
#if !GT_LOCALE_EU
char *pstr_skip(char *p, int count);

int car_display_name(int index)
{
#if GT_LOCALE_US
    return (int)(pstr_skip(GTOS_SYSTEM_DAT->course_names, index) + 1);
#else
    return (int)(pstr_skip(GTOS_SYSTEM_DAT->car_names, index) + 1);
#endif
}
#endif
