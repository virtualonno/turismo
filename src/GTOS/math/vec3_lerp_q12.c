/* Linearly interpolates 3D integer vectors a and b by Q12 weight t into dst. */
#include "hw/psx_intrinsics.h"
#include "math/math_decls.h"

int vec3_lerp_q12(int *dst, int *a, int *b, int t)
{
    int x0 = a[0];
    int y0;
    int z0;
    int b1;
    int b2;
    unsigned int lo0;
    unsigned int hi0;
    unsigned int lo1;
    unsigned int hi1;
    unsigned int lo2;
    unsigned int hi2;

    MIPS_MULT(t, b[0] - x0);
    y0 = a[1];
    b1 = b[1];
    MIPS_MFLO(lo0);
    MIPS_MFHI(hi0);
    lo0 >>= 12;

    MIPS_MULT(t, b1 - y0);
    z0 = a[2];
    b2 = b[2];
    MIPS_MFLO(lo1);
    MIPS_MFHI(hi1);
    lo1 >>= 12;

    MIPS_MULT(t, b2 - z0);
    dst[0] = x0 + (int)((hi0 << 20) | lo0);
    dst[1] = y0 + (int)((hi1 << 20) | lo1);
    MIPS_MFLO(lo2);
    MIPS_MFHI(hi2);
    lo2 >>= 12;
    dst[2] = z0 + (int)((hi2 << 20) | lo2);
    return (int)dst;
}
