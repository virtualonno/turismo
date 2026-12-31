/* Dot product of a 32-bit int vector with a 16-bit Q12 short vector, shifted right by 12. */
#include "hw/psx_intrinsics.h"
#include "../gtmain_internal.h"

int dot_long_short(int *v, short *s)
{
    int sx = s[0];
    int vx = v[0];
    int sy;
    int vy;
    int sz;
    int vz;
    unsigned int lo;
    unsigned int hi;
    unsigned int plo;
    unsigned int phi;

    MIPS_MULT(sx, vx);
    sy = s[1];
    vy = v[1];
    MIPS_MFLO(lo);
    MIPS_MFHI(hi);

    MIPS_MULT(sy, vy);
    sz = s[2];
    vz = v[2];
    MIPS_MFLO(plo);
    MIPS_MFHI(phi);
    lo += plo;
    hi += phi;
    MIPS_MULT(sz, vz);
    hi += (lo < plo);

    MIPS_MFLO(plo);
    MIPS_MFHI(phi);
    lo += plo;
    hi += phi;
    hi += (lo < plo);

    return (int)((hi << 20) | (lo >> 12));
}
