#include "gtmenu_internal.h"

#ifdef VERSION_WEST
#ifdef VERSION_EU
#define POWER_AFTER_PART g_gtmenu_eu_power_after_part
#else
#define POWER_AFTER_PART g_gtmenu_us_power_after_part
#endif
extern int POWER_AFTER_PART;

int get_power_after_part(void)
{
    return *(unsigned short *)&POWER_AFTER_PART;
}
#endif
