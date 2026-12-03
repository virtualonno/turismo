#include "gtmain_internal.h"

void frame_loop_noop_vsync(void)
{
}

int frame_loop_vsync_cb(void)
{
    int ticks;
    int v2;

    ticks = g_gtmain_loop_frame_ticks;
    v2 = g_gtmain_loop_vsync_cb;
    g_gtmain_loop_frame_ticks = ticks + 1;
    g_gtmain_loop_total_ticks += 1;
    return ((int (*)())v2)();
}
