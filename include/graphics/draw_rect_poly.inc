#ifndef DRAW_RECT_POLY_INC_H
#define DRAW_RECT_POLY_INC_H

#include "graphics/gt_render.h"
#include "graphics/ordering_table.h"

static __inline__ void *draw_rect_poly_emit(void *ot, const void *rect, unsigned int color)
{
    const unsigned int *r = (const unsigned int *)rect;
    unsigned int r0 = r[0];
    unsigned int r1 = r[1];
    int y0 = (int)r0 >> 16;
    int x0 = (short)r0;
    int y1 = (int)r1 >> 16;
    int x1 = (short)r1;
    int cy = y1 < y0;
    int cx;
    struct PolyF4 *p;
    unsigned int link;
    unsigned int ot_next;

    y0 += cy;
    y1 += cy ^ 1;
    p = (struct PolyF4 *)g_gpu_pkt_ptr;
    p->tag = 0x05000000;
    color ^= 0x29000000;
    cx = x1 < x0;
    x0 += cx;
    x1 += cx ^ 1;
    p->rgb0 = color;
    p->x0 = x0;
    p->y0 = y0;
    p->x1 = x1;
    p->y1 = y0;
    p->x2 = x0;
    p->y2 = y1;
    p->x3 = x1;
    p->y3 = y1;
    link = (unsigned int)((unsigned long)p << 8);
    LWL_OFF(ot_next, ot, 2);
    SWL_OFF(link, ot, 2);
    SWL_OFF(ot_next, p, 2);
    g_gpu_pkt_ptr = (unsigned int *)(p + 1);
    return p;
}

#endif
