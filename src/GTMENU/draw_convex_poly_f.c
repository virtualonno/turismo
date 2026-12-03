#include "gtmenu_internal.h"

unsigned char *draw_convex_poly_f(unsigned int *ot, unsigned int *points, int count, unsigned int color)
{
    unsigned char *last;
    int lo, hi;
    unsigned char *first, *p, *prim;
    unsigned int a, b, link, head;

    color ^= 0x29000000;
    lo = 0;
    hi = count - 1;
    last = g_gtmenu_pkt_ptr;
    p = last;
    first = last;
    a = points[lo];
    b = points[hi];
    if (count >= 4) {
        while (lo < hi) {
            prim = p;
            p += 24;
            __asm__("swl %1, %0" : "=m"(prim[2]) : "r"((unsigned int)p << 8));
            ++lo;
            --hi;
            prim[3] = 5;
            ((unsigned int *)prim)[1] = color;
            ((unsigned int *)prim)[2] = a;
            ((unsigned int *)prim)[3] = b;
            a = points[lo];
            b = points[hi];
            ((unsigned int *)prim)[4] = a;
            ((unsigned int *)prim)[5] = b;
            last = prim;
        }
    }
    if (lo == hi) {
        prim = p;
        color &= ~0x08000000;
        p += 20;
        __asm__("swl %1, %0" : "=m"(prim[2]) : "r"((unsigned int)p << 8));
        ++lo;
        prim[3] = 4;
        ((unsigned int *)prim)[1] = color;
        ((unsigned int *)prim)[2] = a;
        ((unsigned int *)prim)[3] = b;
        a = points[lo];
        ((unsigned int *)prim)[4] = a;
        last = prim;
    }
    head = (unsigned int)first << 8;
    __asm__("lwl %0, %1" : "=r"(link) : "m"(((unsigned char *)ot)[2]));
    __asm__("swl %1, %0" : "=m"(((unsigned char *)ot)[2]) : "r"(head));
    __asm__("swl %1, %0" : "=m"(last[2]) : "r"(link));
    g_gtmenu_pkt_ptr = p;
    return last;
}
