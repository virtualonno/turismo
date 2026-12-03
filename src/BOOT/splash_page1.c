/* Draws splash page 1's tiles into the current splash ordering table. */
#include "boot_internal.h"


void draw_splash_page1(int xy, unsigned int rgb)
{
    draw_splash_tiles(g_boot_splash_ot_cur, xy, 0x7ff40000, 13, rgb);
}

int g_boot_prim_buf_idx;
int g_boot_disp[64];
int g_boot_disp_mask_state;
