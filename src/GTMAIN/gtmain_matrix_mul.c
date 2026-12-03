#include "gt_render.h"
#include "gtmain_internal.h"

/* Matrix library: dst = lhs * rhs on the GTE, one rhs column per MVMVA; dst may be rhs. */

void matrix_mul(short *dst, int *lhs, int *rhs)
{
    unsigned int w0, w1, w2, w3, w4;
    int c0x, c0y, c0z;
    int c1x, c1y, c1z;
    int c2x, c2y, c2z;

    {
        volatile unsigned int *m = (volatile unsigned int *)lhs;
        unsigned int m0, m1;

        m0 = m[0];
        m1 = m[1];
        __asm__ volatile ("ctc2 %0, $0" : : "r"(m0));
        m0 = m[2];
        __asm__ volatile ("ctc2 %0, $1" : : "r"(m1));
        m1 = m[3];
        __asm__ volatile ("ctc2 %0, $2" : : "r"(m0));
        m0 = m[4];
        __asm__ volatile ("ctc2 %0, $3" : : "r"(m1));
        __asm__ volatile ("ctc2 %0, $4" : : "r"(m0));
    }

    w0 = rhs[0];
    w3 = rhs[3];
    w1 = rhs[1];
    __asm__ volatile (".set noreorder; mtc2 %0, $0; mtc2 %1, $1; .set reorder"
                      : : "r"((w0 & 0xffff) | (w1 & 0xffff0000)), "r"(w3));
    GTE_RTV0();

    w0 >>= 16;
    w2 = rhs[2];
    w3 >>= 16;
    w0 |= w2 << 16;
    GTE_MFC2(9, c0x);
    GTE_MFC2(10, c0y);
    GTE_MFC2(11, c0z);
    __asm__ volatile (".set noreorder; mtc2 %0, $0; mtc2 %1, $1; .set reorder"
                      : : "r"(w0), "r"(w3));
    GTE_RTV0();

    w0 = w1 & 0xffff;
    w0 |= w2 & 0xffff0000;
    w4 = rhs[4];
    GTE_MFC2(9, c1x);
    GTE_MFC2(10, c1y);
    GTE_MFC2(11, c1z);
    __asm__ volatile (".set noreorder; mtc2 %0, $0; mtc2 %1, $1; .set reorder"
                      : : "r"(w0), "r"(w4));
    GTE_RTV0();

    dst[0] = c0x;
    dst[3] = c0y;
    dst[6] = c0z;
    dst[1] = c1x;
    dst[4] = c1y;
    dst[7] = c1z;

    GTE_MFC2(9, c2x);
    GTE_MFC2(10, c2y);
    GTE_MFC2(11, c2z);
    dst[2] = c2x;
    dst[5] = c2y;
    dst[8] = c2z;
}

/* out = a + b for three-component int vectors; returns out. */

int *vector_add(int *out, int *a, int *b)
{
    int ax;
    int ay;
    int az;
    int bx;
    int by;
    int bz;

    ax = a[0];
    ay = a[1];
    az = a[2];
    bx = b[0];
    by = b[1];
    bz = b[2];
    out[0] = ax + bx;
    out[1] = ay + by;
    out[2] = az + bz;
    return out;
}
