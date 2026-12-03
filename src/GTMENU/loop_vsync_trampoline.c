#include "gtmenu_internal.h"

int loop_vsync_trampoline(void)
{
    int ticks;
    int v2;

    ticks = g_gtmenu_loop_frame_ticks;
    v2 = g_gtmenu_loop_vsync_hook;
    g_gtmenu_loop_frame_ticks = ticks + 1;
    g_gtmenu_loop_vblank_count += 1;
    return ((int (*)())v2)();
}
