#include "gtmenu_internal.h"

extern int g_gtmenu_end_screen_ot_cur;

void end_screen_draw(void)
{
    draw_end_screen_strips(g_gtmenu_end_screen_ot_cur, 0, 0x3fe80000, 0xa);
}

int g_gtmenu_end_screen_ticks = 0;

void end_screen_tick(void)
{
    g_gtmenu_end_screen_ticks += 1;
}

int end_screen_is_done(void)
{
    return (unsigned char)(g_gtmenu_end_screen_ticks < 0x1f4) ^ 1;
}
