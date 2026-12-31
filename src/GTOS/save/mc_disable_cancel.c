#include "../gtos_internal.h"

void mc_disable_cancel(void)
{
    g_gtos_mc_save_area[0x1f065] = 0;
}

void mc_enable_cancel(void)
{
    g_gtos_mc_save_area[0x1f065] = 1;
}
