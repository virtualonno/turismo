/* Transposes a 3x3 rotation matrix; dst may be src. */
#include "gtmenu_internal.h"

void gtmenu_matrix_transpose(short *dst, short *src)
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

asm("\t.globl\tmatrix_transpose\nmatrix_transpose = gtmenu_matrix_transpose\n");
