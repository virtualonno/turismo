#include <sys/types.h>
#include <libgte.h>
#include <inline_c.h>
#include "gtmenu_internal.h"

void matrix_mul_svec(SVECTOR *out, const MATRIX *matrix, const SVECTOR *in)
{
    int y;

    {
        const volatile unsigned int *m = (const volatile unsigned int *)matrix;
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
    gte_ldv0(in);
    __asm__ volatile ("nop; nop; c2 0x486012");
    __asm__ volatile ("swc2 $9, 0(%0)" : : "r"(out) : "memory");
    __asm__ volatile ("mfc2 %0, $10" : "=r"(y));
    __asm__ volatile ("swc2 $11, 4(%0)" : : "r"(out) : "memory");
    out->vy = y;
}

void matrix_negate_y_row(unsigned int *dst, unsigned int *src)
{
    unsigned int mask = 0xffff0000;
    unsigned int one = 0x10000;
    unsigned int w1, w2;
    if (src != dst) {
        unsigned int w0, w3, w4;
        w0 = src[0];
        w3 = src[3];
        dst[0] = w0;
        w4 = src[4];
        dst[3] = w3;
        dst[4] = w4;
    }
    w2 = -src[2];
    w1 = src[1];
    if ((w2 & 0xffff) != 0) {
        w2 += one;
    }
    dst[2] = w2;
    dst[1] = (w1 ^ mask) + one;
}
