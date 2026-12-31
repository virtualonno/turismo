#include "graphics/gt_render.h"
#include "hw/psx_hw.h"
#include "../gtos_internal.h"
#include "graphics/gpu_prim_helpers.h"

unsigned int *add_draw_area(unsigned int *ot, unsigned int offset, unsigned int top_left, unsigned int bottom_right)
{
    unsigned int *p = g_gpu_pkt_ptr;
    unsigned int link;
    unsigned int ot_next;

    p[0] = 0x03000000;
    link = (unsigned int)((unsigned long)p << 8);
    p[1] = top_left | 0xe3000000;
    p[2] = bottom_right | 0xe4000000;
    p[3] = offset | 0xe5000000;
    LWL_OFF(ot_next, ot, 2);
    SWL_OFF(link, ot, 2);
    SWL_OFF(ot_next, p, 2);
    g_gpu_pkt_ptr = p + 4;
    return p;
}

/* Draw-mode packet (GP0 0xE1) linked into an ordering table entry: the font's
   texture page, keeping GPUSTAT bits 9-10 (dither, draw to display area). */

#define FONT_EMIT_TPAGE_FN add_tpage
#include "font/font_emit_tpage.inc"
#undef FONT_EMIT_TPAGE_FN
