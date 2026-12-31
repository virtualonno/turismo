#include "graphics/gt_render.h"
#include "../gtmenu_internal.h"
#include "hw/psx_intrinsics.h"

typedef struct ConvexPolyPkt {
    unsigned char tag_lo[3];
    unsigned char len;
    unsigned int color;
    unsigned int v[4];
} ConvexPolyPkt;

unsigned char *draw_convex_poly_f(unsigned int *ot, unsigned int *points, int count, unsigned int color)
{
    ConvexPolyPkt *last;
    int lo, hi;
    unsigned char *first, *p;
    ConvexPolyPkt *prim;
    unsigned int a, b, link, head;

    color ^= 0x29000000;
    lo = 0;
    hi = count - 1;
    p = (unsigned char *)g_gpu_pkt_ptr;
    last = (ConvexPolyPkt *)p;
    first = p;
    a = points[lo];
    b = points[hi];
    if (count >= 4) {
        while (lo < hi) {
            prim = (ConvexPolyPkt *)p;
            p += 24;
            PSX_OT_STORE_MEM_NV(prim->tag_lo[2], (unsigned int)p << 8);
            ++lo;
            --hi;
            prim->len = 5;
            prim->color = color;
            prim->v[0] = a;
            prim->v[1] = b;
            a = points[lo];
            b = points[hi];
            prim->v[2] = a;
            prim->v[3] = b;
            last = prim;
        }
    }
    if (lo == hi) {
        prim = (ConvexPolyPkt *)p;
        color &= ~0x08000000;
        p += 20;
        PSX_OT_STORE_MEM_NV(prim->tag_lo[2], (unsigned int)p << 8);
        ++lo;
        prim->len = 4;
        prim->color = color;
        prim->v[0] = a;
        prim->v[1] = b;
        a = points[lo];
        prim->v[2] = a;
        last = prim;
    }
    head = (unsigned int)first << 8;
    LWL_OFF(link, ot, 2);
    SWL_OFF(head, ot, 2);
    PSX_OT_STORE_MEM_NV(last->tag_lo[2], link);
    g_gpu_pkt_ptr = p;
    return (unsigned char *)last;
}
