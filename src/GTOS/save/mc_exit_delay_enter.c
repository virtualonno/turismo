#include "../gtos_internal.h"
#include "../gtos_data_externs.h"


int mc_exit_delay_enter(void)
{
    *(char *)&g_gtos_eu_replay_launch_flag = 1;
    g_gtos_fade_delay_timer_eu = 0x18;
    return 0;
}
