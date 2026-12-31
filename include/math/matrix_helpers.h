#ifndef MATRIX_HELPERS_H
#define MATRIX_HELPERS_H

#include <sys/types.h>
#include <libgte.h>

extern void matrix_scale_vec(MATRIX *dst, MATRIX *src, SVECTOR *scale);

static inline void gt_matrix_neg_y_inline(unsigned int *dst, unsigned int *src)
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

#endif
