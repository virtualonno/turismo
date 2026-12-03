#include "gtos_internal.h"

int root_screen_draw(void)
{
    return 0;
}

int root_screen_enter(void)
{
    *(char *)&g_gtos_root_transition_timer = 0x18;
    *(char *)&g_gtos_root_returning_flag = 0;
    return 0;
}

int root_screen_return(void)
{
    *(char *)&g_gtos_root_returning_flag = 1;
    *(char *)&g_gtos_root_transition_timer = 0x18;
    return 0;
}
