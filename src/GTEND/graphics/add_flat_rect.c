#include "graphics/gt_render.h"
#include "../gtend_internal.h"


unsigned int *add_flat_rect(unsigned int *ot, unsigned int *rect, unsigned int color)
{
    unsigned int r0 = rect[0];
    unsigned int r1 = rect[1];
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
    p = g_gtend_prim_buf_cur;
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
    link = (unsigned int)p << 8;
    LWL_OFF(ot_next, ot, 2);
    SWL_OFF(link, ot, 2);
    SWL_OFF(ot_next, p, 2);
    g_gtend_prim_buf_cur = p + 1;
    return p;
}
