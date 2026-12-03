#include "gt_render.h"
#include "gtos_internal.h"


void add_poly_f3(char *ot, unsigned int *verts, unsigned int color)
{
    unsigned int **pp = &g_gtos_gpu_pkt_ptr;
    unsigned int *p = *pp;
    unsigned int prev_tag;
    unsigned int link = (unsigned int)p << 8;
    p[0] = 0x04000000;
    p[1] = (color & 0x00ffffff) | 0x20000000;
    p[2] = verts[0];
    p[3] = verts[1];
    p[4] = verts[2];
    LWL_OFF(prev_tag, ot + 2, 0);
    SWL_OFF(link, ot, 2);
    SWL_OFF(prev_tag, p, 2);
    *pp = p + 5;
}
