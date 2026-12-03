#include "gtmenu_internal.h"

static int carwash_has_car(void)
{
    int active;

    active = *(char *)&g_gtmenu_carwash_active_flag;
    return active;
}
