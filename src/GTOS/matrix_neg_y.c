/* Copies a packed MATRIX with its second row (m10, m11, m12) negated; dst may be src. */
#include "gtos_internal.h"

void matrix_neg_y(unsigned int *dst, unsigned int *src)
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
