/* Draws splash page 0's tiles into the current splash ordering table. */
#include "boot_internal.h"


void draw_splash_page0(int xy, unsigned int rgb)
{
    draw_splash_tiles(g_boot_splash_ot_cur, xy, 0x7fe80000, 10, rgb);
}

int g_boot_prim_buf_end;
int s_boot_pad_splash_page0;
int g_boot_prim_buf_base[2];
