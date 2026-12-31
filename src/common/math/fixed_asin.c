/* Fixed-point Q12 arcsine and atan2 lookup routines. */
#include "hw/psx_intrinsics.h"

extern short k_asin_q12_table[];
extern short k_atan_q12_table[];
extern signed char k_atan2_octant_xor[];
extern short k_atan2_octant_offset[];

int fixed_asin(short x)
{
    int result;

    if (x < -4095)
        result = -1024;
    else if (x >= 4096)
        result = 1024;
    else if (x >= 0)
        result = k_asin_q12_table[x];
    else
        result = (short)-k_asin_q12_table[-x];
    return result;
}

/* Fixed-point Q12 atan2(y, x) returning an angle in 0..4095 via octant table lookup. */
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
    if (x < 0) {
        oct |= 4;
    }
    if (y < 0) {
        oct |= 2;
    }
    if (ay < ax) {
        oct |= 1;
    }
    {
        int idx = oct << 1;
        const short *off_entry;

        tbl = k_atan_q12_table;
        off_entry = (const short *)((const char *)k_atan2_octant_offset + idx);
        off = *off_entry;
        xmask = k_atan2_octant_xor[oct];
        MIPS_MFLO(q);
        v = tbl[q];
        return (short)((v ^ xmask) + off);
    }
}
