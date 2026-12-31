#include "graphics/gt_render.h"
#include "../gtmenu_internal.h"
#include "graphics/gpu_prim_helpers.h"

unsigned int *emit_draw_area_prim(unsigned int *ot, unsigned int offset, unsigned int top_left, unsigned int bottom_right)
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
