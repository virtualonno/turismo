#include "gtmain_internal.h"

void gtmain_matrix_transpose(short *dst, short *src)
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
asm("\t.globl\tmatrix_transpose\nmatrix_transpose = gtmain_matrix_transpose\n");
