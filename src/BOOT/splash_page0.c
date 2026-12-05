/* Draws splash page 0's tiles into the current splash ordering table. */
#include "boot_internal.h"


void draw_splash_page0(int xy, unsigned int rgb)
{
    draw_splash_tiles((unsigned int *)g_boot_splash_ot_node.cur, xy, 0x7fe80000, 10, rgb);
}

int g_boot_prim_buf_end;
int g_boot_prim_buf_base[2];
