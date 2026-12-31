/* Emits 1 to 4 LINE_F2 primitives drawing a 1-pixel rectangle outline. */
#include "graphics/gt_render.h"
#include "graphics/ordering_table.h"


unsigned int *draw_rect_outline(unsigned int *ot, const void *rect, unsigned int color)
{
    void *ot_r = ot;
    GpuLineF2 *p;
    GpuLineF2 *head;
    GpuLineF2 *last;
    unsigned int next_link;
    const int *words = rect;
    int w0 = words[0];
    int w1 = words[1];
    /* kept: GCC 2.7.2 local-alloc keeps ot in $a0 without the entry $t3 copy when $4 is unpinned. */
    register int y0 __asm__("$4") = w0 >> 16;
    int t;
    int x0;
    int x1;
    int y1;
    int x1_shifted;

    t = (unsigned int)w0 << 16;
    x0 = t >> 16;
    t = x0;
    x1_shifted = (unsigned int)w1 << 16;
    y1 = w1 >> 16;
    x1 = x1_shifted >> 16;

    if (x1 < x0) {
        x0 = x1;
        x1 = t;
    }
    if (y1 < y0) {
        int ty = y0;
        y0 = y1;
        y1 = ty;
    }

    last = (GpuLineF2 *)g_gpu_pkt_ptr;
    color ^= 0x41000000;
    p = last;
    head = last;
    if (x0 == x1 || y0 == y1) {
        *(unsigned int *)p = 0x03000000;
        p->color = color;
        p->x0 = x0;
        p->y0 = y0;
        p->x1 = x1;
        p->y1 = y1;
        p++;
    } else {
        next_link = ((unsigned int)p + sizeof(GpuLineF2)) << 8;
        SWL_OFF(next_link, p, 2);
        p->len = 3;
        p->color = color;
        p->x0 = x0;
        p->y0 = y0;
        p->x1 = x1;
        p->y1 = y0;
        p++;
        next_link = ((unsigned int)p + sizeof(GpuLineF2)) << 8;
        SWL_OFF(next_link, p, 2);
        p->len = 3;
        p->color = color;
        p->x0 = x0;
        p->y0 = y1;
        p->x1 = x1;
        p->y1 = y1;
        last = p;
        p = last + 1;
        if (y1 - y0 >= 2) {
            next_link = ((unsigned int)p + sizeof(GpuLineF2)) << 8;
            SWL_OFF(next_link, p, 2);
            y0++;
            y1--;
            p->len = 3;
            p->color = color;
            p->x0 = x0;
            p->y0 = y0;
            p->x1 = x0;
            p->y1 = y1;
            p++;
            next_link = ((unsigned int)p + sizeof(GpuLineF2)) << 8;
            SWL_OFF(next_link, p, 2);
            p->len = 3;
            p->color = color;
            p->x0 = x1;
            p->y0 = y0;
            p->x1 = x1;
            p->y1 = y1;
            last = p;
            p = last + 1;
        }
    }
    {
        unsigned int head_link = (unsigned int)head << 8;
        unsigned int ot_next;
        LWL_OFF(ot_next, ot_r, 2);
        SWL_OFF(head_link, ot_r, 2);
        SWL_OFF(ot_next, last, 2);
    }
    g_gpu_pkt_ptr = (unsigned int *)p;
    return last;
}
