#include "gtmain_internal.h"

int race_menu_root_update(void)
{
    int phase;
    int v2;
    int v3;

    phase = *(char *)&g_gtmain_menu_transition_phase;
    v2 = 0;
    if (phase == 0) {
        menu_stack_push((struct GTScreenDescriptor *)g_gtmain_next_menu_screen_ptr);
        v2 = 3;
    } else {
        v3 = *(unsigned char *)g_gtmain_menu_transition_timer - 0x1;
        *(char *)g_gtmain_menu_transition_timer = v3;
        if (v3 << 0x18 <= 0) {
            v2 = 7;
        }
    }
    return v2;
}

int race_menu_root_draw(void)
{
    return 0;
}

int race_menu_root_init(void)
{
    *(char *)&g_gtmain_menu_transition_timer = 0x18;
    *(char *)&g_gtmain_menu_transition_phase = 0;
    return 0;
}

int race_menu_root_exit(void)
{
    *(char *)&g_gtmain_menu_transition_phase = 1;
    *(char *)&g_gtmain_menu_transition_timer = 0x18;
    return 0;
}

int race_menu_exit_update(void)
{
    int timer;

    timer = *(unsigned char *)g_gtmain_menu_transition_timer - 0x1;
    *(char *)g_gtmain_menu_transition_timer = timer;
    return 0 - (unsigned char)(timer << 0x18 < 1) & 7;
}

int race_menu_exit_draw(void)
{
    return 0;
}

int race_menu_exit_init(void)
{
    *(char *)&g_gtmain_menu_transition_timer = 0x18;
    return 0;
}
