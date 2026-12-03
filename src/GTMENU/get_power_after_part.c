#include "gtmenu_internal.h"

int get_power_after_part(void)
{
    return *(unsigned short *)&g_gtmenu_tune_stats_after;
}
