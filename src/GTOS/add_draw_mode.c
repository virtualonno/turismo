#include "gt_render.h"
#include "gtos_internal.h"


void *add_draw_mode(unsigned int *ot, unsigned short mode)
{
    unsigned int *p = g_gtos_gpu_pkt_ptr;
    unsigned int link;
    unsigned int ot_next;

    p[0] = 0x01000000;
    link = (unsigned int)p << 8;
    p[1] = 0xe1000000 | mode;
    LWL_OFF(ot_next, ot, 2);
    SWL_OFF(link, ot, 2);
    SWL_OFF(ot_next, p, 2);
    g_gtos_gpu_pkt_ptr = p + 2;
    return p;
}
