#include "gtmenu_internal.h"

#ifdef VERSION_US
extern int g_gtmenu_us_power_before_part;
#define POWER_BEFORE_PART g_gtmenu_us_power_before_part
#else
extern int g_gtmenu_tune_stats_before;
#define POWER_BEFORE_PART g_gtmenu_tune_stats_before
#endif

int get_power_before_part(void)
{
    return *(unsigned short *)&POWER_BEFORE_PART;
}
