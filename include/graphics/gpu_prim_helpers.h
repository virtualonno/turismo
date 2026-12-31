#ifndef GPU_PRIM_HELPERS_H
#define GPU_PRIM_HELPERS_H

#include "graphics/gt_render.h"

extern char *g_gpu_pkt_ptr;

static inline unsigned int *gt_add_draw_area_inline(unsigned int *ot, unsigned int offset, unsigned int top_left, unsigned int bottom_right)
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

static inline void gt_draw_flat_triangle_inline(char *ot, unsigned int *verts, unsigned int color)
{
    char **pp = &g_gpu_pkt_ptr;
    unsigned int *p = *pp;
    unsigned int prev_tag;
    unsigned int link = (unsigned int)((unsigned long)p << 8);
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

static inline unsigned int *gt_draw_line_f2_inline(unsigned int *ot, unsigned int *coords, unsigned int color)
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

#endif
