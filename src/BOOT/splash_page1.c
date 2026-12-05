#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "disp_state.h"
#include "boot_internal.h"

/* Draws splash page 1's tiles into the current splash ordering table. */


void draw_splash_page1(int xy, unsigned int rgb)
{
    draw_splash_tiles((unsigned int *)g_boot_splash_ot_node.cur, xy, 0x7ff40000, 13, rgb);
}

int g_boot_prim_buf_idx;
DispState g_boot_disp;

/* Draws one splash stage at level and the next at 0x80 - level, or black
   when there is no stage. */

void splash_crossfade(int (*stage)(int, int), int (*next)(int, int), int level)
{
    int next_level;
    int gray;
    int next_gray;

    next_level = 0x80 - level;
    if (stage != 0) {
        gray = level & 0xff;
        stage(0, gray | gray << 8 | gray << 0x10 | 0x3000000);
    }
    if (next != 0) {
        next_gray = next_level & 0xff;
        next(0, next_gray | next_gray << 8 | next_gray << 0x10 | 0x1000000);
    }
    if (stage == 0) {
        splash_fill_black();
    }
}
