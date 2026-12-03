#include "gt_render.h"
#include "gtos_internal.h"

/* Matrix library: transposes a 3x3 matrix into dst; dst may be src. */

void matrix_transpose(short *dst, short *src)
{
    if (src != dst) {
        dst[0] = src[0];
        dst[1] = src[3];
        dst[2] = src[6];
        dst[3] = src[1];
        dst[4] = src[4];
        dst[5] = src[7];
        dst[6] = src[2];
        dst[7] = src[5];
        dst[8] = src[8];
    } else {
        short elem_a, elem_b;
        elem_a = src[3]; elem_b = src[1]; dst[1] = elem_b; dst[3] = elem_a;
        elem_a = src[6]; elem_b = src[2]; dst[2] = elem_b; dst[6] = elem_a;
        elem_a = src[7]; elem_b = src[5]; dst[5] = elem_b; dst[7] = elem_a;
    }
}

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
