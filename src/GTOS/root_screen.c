#include "gtos_internal.h"

extern int g_gtos_root_child_screen_eu;
extern int g_gtos_root_exiting_flag_eu;

int root_screen_update(void)
{
    int exiting;
    int v2;
    int v3;

    exiting = *(char *)&g_gtos_root_exiting_flag_eu;
    v2 = 0;
    if (exiting == 0) {
        menu_stack_push((struct GTScreenDescriptor *)g_gtos_root_child_screen_eu);
        v2 = 3;
    } else {
        v3 = *(unsigned char *)g_gtos_exit_fade_timer_eu - 0x1;
        *(char *)g_gtos_exit_fade_timer_eu = v3;
        if (v3 << 0x18 <= 0) {
            v2 = 7;
        }
    }
    return v2;
}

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
