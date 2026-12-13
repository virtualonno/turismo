#include "gt_render.h"
#include "psx_hw.h"
#include "gtos_internal.h"

void *add_draw_area(unsigned int *ot, unsigned int offset, unsigned int top_left, unsigned int bottom_right)
{
#include "add_draw_area.inc"
}

/* Draw-mode packet (GP0 0xE1) linked into an ordering table entry: the font's
   texture page, keeping GPUSTAT bits 9-10 (dither, draw to display area). */

void *add_tpage(unsigned short *font, void *ot)
{
#include "font_emit_tpage.inc"
}
