#include "gt_render.h"
#include "gtmain_internal.h"


void *draw_line_f2(unsigned int *ot, unsigned int *coords, unsigned int color)
{
    unsigned int w0 = coords[0];
    unsigned int w1 = coords[1];
    unsigned int *p = g_gtmain_prim_alloc_ptr;
    unsigned int link;
    unsigned int ot_next;

    p[0] = 0x03000000;
    link = (unsigned int)p << 8;
    p[1] = color ^ 0x41000000;
    p[2] = w0;
    p[3] = w1;
    LWL_OFF(ot_next, ot, 2);
    SWL_OFF(link, ot, 2);
    SWL_OFF(ot_next, p, 2);
    g_gtmain_prim_alloc_ptr = p + 4;
    return p;
}
