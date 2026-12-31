#include "graphics/gt_render.h"
#include "graphics/ordering_table.h"
#include "graphics/gpu_prim_helpers.h"


unsigned int *draw_line_f2(unsigned int *ot, unsigned int *coords, unsigned int color)
{
    unsigned int w0 = ((unsigned int *)coords)[0];
    unsigned int w1 = ((unsigned int *)coords)[1];
    unsigned int *p = g_gpu_pkt_ptr;
    unsigned int link;
    unsigned int ot_next;

    p[0] = 0x03000000;
    link = (unsigned int)((unsigned long)p << 8);
    p[1] = color ^ 0x41000000;
    p[2] = w0;
    p[3] = w1;
    LWL_OFF(ot_next, ot, 2);
    SWL_OFF(link, ot, 2);
    SWL_OFF(ot_next, p, 2);
    g_gpu_pkt_ptr = p + 4;
    return p;
}
