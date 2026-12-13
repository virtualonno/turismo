#include "system_dat.h"
#ifdef VERSION_US
/* The machine name string for a car index. */
char *pstr_skip(char *p, int count);

int machine_name(int car)
{
    return (int)(pstr_skip(GTOS_SYSTEM_DAT->car_names, car) + 1);
}
#endif
