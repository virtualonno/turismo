#include "gt_render.h"
#include "gtmain_internal.h"


void *gtmain_add_draw_area(unsigned int *ot, unsigned int offset, unsigned int top_left, unsigned int bottom_right)
{
    unsigned int *p = g_gtmain_prim_alloc_ptr;
    unsigned int link;
    unsigned int ot_next;

    p[0] = 0x03000000;
    link = (unsigned int)p << 8;
    p[1] = top_left | 0xe3000000;
    p[2] = bottom_right | 0xe4000000;
    p[3] = offset | 0xe5000000;
    LWL_OFF(ot_next, ot, 2);
    SWL_OFF(link, ot, 2);
    SWL_OFF(ot_next, p, 2);
    g_gtmain_prim_alloc_ptr = p + 4;
    return p;
}
asm("\t.globl\tadd_draw_area\nadd_draw_area = gtmain_add_draw_area\n");
