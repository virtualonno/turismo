#include "hw/gte_inline.h"

void matrix_mul_svec(SVECTOR *out, const MATRIX *matrix, const SVECTOR *in)
{
    int y;

    GTE_LOAD_MAT5((const int *)matrix, 0, 1, 2, 3, 4);
    gte_ldv0(in);
    GTE_RTV0();
    __asm__ volatile ("swc2 $9, 0(%0)" : : "r"(out) : "memory");
    GTE_MFC2(10, y);
    __asm__ volatile ("swc2 $11, 4(%0)" : : "r"(out) : "memory");
    out->vy = y;
}
