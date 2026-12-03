/* Fixed-point Q12 atan2(y, x) returning an angle in 0..4095 via octant table lookup. */
#include "psx_hw.h"
#include "gtmenu_internal.h"

extern short k_gtmenu_atan_table[];
extern signed char k_gtmenu_atan2_octant_masks[];
extern short k_gtmenu_atan2_octant_offsets[];

int fixed_atan2(int x, int y)
{
    int ay;
    int ax;
    int num;
    int den;
    int q;
    int oct;
    int off;
    int xmask;
    short *tbl;
    int v;

    y = (short)y;
    x = (short)x;
    if ((y | x) == 0) {
        return 0;
    }
    ay = y;
    if (ay < 0) {
        ay = -ay;
    }
    ax = x;
    if (ax < 0) {
        ax = -ax;
    }
    if (ay >= ax) {
        den = ay;
        num = ax << 12;
    } else {
        num = ay << 12;
        den = ax;
    }
    MIPS_DIV_START(num, den);
    oct = 0;
    __asm__("" : "=r"(oct) : "0"(oct));
    if (x < 0) {
        oct = 4;
    }
    if (y < 0) {
        oct |= 2;
    }
    if (ay < ax) {
        oct |= 1;
    }
    {
        int idx = oct << 1;

        tbl = k_gtmenu_atan_table;
        off = *(short *)((char *)k_gtmenu_atan2_octant_offsets + idx);
        xmask = k_gtmenu_atan2_octant_masks[oct];
        MIPS_MFLO(q);
        v = tbl[q];
        return (short)((v ^ xmask) + off);
    }
}
