#include "system_dat.h"
#ifndef VERSION_EU
char *pstr_skip(char *p, int count);

int car_display_name(int index)
{
#ifdef VERSION_US
    return (int)(pstr_skip(GTOS_SYSTEM_DAT->course_names, index) + 1);
#else
    return (int)(pstr_skip(GTOS_SYSTEM_DAT->car_names, index) + 1);
#endif
}
#endif
