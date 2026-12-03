#include <sys/types.h>
#include <libgte.h>
#include <inline_c.h>
#include "gtmain_internal.h"

/* Shifts each element of a 3x3 matrix right by shift, or left when shift is negative.
   Entered directly or by fallthrough from gtmain_matrix_shift_left (gtmain_matrix_shift_left.s). */

void matrix_shift_right(short *dst, short *src, int shift)
{
    if (shift != 0 || src != dst) {
        int m0 = src[0];
        int m1 = src[1];
        int m2 = src[2];
        int m3 = src[3];
        int m4 = src[4];
        int m5 = src[5];
        int m6 = src[6];
        int m7 = src[7];
        int m8 = src[8];
        if (shift >= 0) {
            m0 >>= shift;
            m1 >>= shift;
            m2 >>= shift;
            m3 >>= shift;
            m4 >>= shift;
            m5 >>= shift;
            m6 >>= shift;
            m7 >>= shift;
            m8 >>= shift;
        } else {
            shift = -shift;
            m0 <<= shift;
            m1 <<= shift;
            m2 <<= shift;
            m3 <<= shift;
            m4 <<= shift;
            m5 <<= shift;
            m6 <<= shift;
            m7 <<= shift;
            m8 <<= shift;
        }
        dst[0] = m0;
        dst[1] = m1;
        dst[2] = m2;
        dst[3] = m3;
        dst[4] = m4;
        dst[5] = m5;
        dst[6] = m6;
        dst[7] = m7;
        dst[8] = m8;
    }
}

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
        short elem_lower, elem_upper;
        elem_lower = src[3]; elem_upper = src[1]; dst[1] = elem_upper; dst[3] = elem_lower;
        elem_lower = src[6]; elem_upper = src[2]; dst[2] = elem_upper; dst[6] = elem_lower;
        elem_lower = src[7]; elem_upper = src[5]; dst[5] = elem_upper; dst[7] = elem_lower;
    }
}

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
