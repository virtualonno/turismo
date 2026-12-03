#include <sys/types.h>
#include <libgte.h>
#include "gt_render.h"

void matrix_scale_vec(MATRIX *dst, MATRIX *src, SVECTOR *scale)
{
    int factor;
    int w0, w1, w2, w3;
    int scale_z;
    int high;
    int middle;
    int m12;

    factor = ((int *)scale)[0];
    w0 = ((int *)src)[0];
    w1 = ((int *)src)[1];
    high = w0 >> 16;
    __asm__ volatile (
        ".set noreorder\n\t"
        "mtc2 %0, $8\n\t"
        "mtc2 %1, $9\n\t"
        "mtc2 %2, $10\n\t"
        "mtc2 %3, $11\n\t"
        ".set reorder"
        : : "r"(factor), "r"(w0), "r"(high), "r"(w1));
    w1 >>= 16;
    factor >>= 16;
    GTE_GPF12();

    w2 = ((int *)src)[2];
    w3 = ((int *)src)[3];
    high = w2 >> 16;
    GTE_SWC2_V(9, *(int *)&dst->m[0][0]);
    GTE_MFC2(10, middle);
    GTE_SWC2_V(11, *(int *)&dst->m[0][2]);
    __asm__ volatile (
        ".set noreorder\n\t"
        "mtc2 %0, $8\n\t"
        "mtc2 %1, $9\n\t"
        "mtc2 %2, $10\n\t"
        "mtc2 %3, $11\n\t"
        ".set reorder"
        : : "r"(factor), "r"(w1), "r"(w2), "r"(high));
    dst->m[0][1] = middle;
    scale_z = ((int *)scale)[1];
    GTE_GPF12();

    high = w3 >> 16;
    src = (MATRIX *)((int *)src)[4];
    GTE_MFC2(9, middle);
    GTE_SWC2_V(10, *(int *)&dst->m[1][1]);
    GTE_MFC2(11, m12);
    __asm__ volatile (
        ".set noreorder\n\t"
        "mtc2 %0, $8\n\t"
        "mtc2 %1, $9\n\t"
        "mtc2 %2, $10\n\t"
        "mtc2 %3, $11\n\t"
        ".set reorder"
        : : "r"(scale_z), "r"(w3), "r"(high), "r"(src));
    dst->m[1][0] = middle;
    dst->m[1][2] = m12;
    GTE_GPF12();

    GTE_SWC2_V(9, *(int *)&dst->m[2][0]);
    GTE_MFC2(10, middle);
    GTE_SWC2_V(11, *(int *)&dst->m[2][2]);
    dst->m[2][1] = middle;
}
