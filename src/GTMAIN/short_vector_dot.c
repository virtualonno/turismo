#include "gtmain_internal.h"
#include "gte_inline.h"

int short_vector_dot(int *vec_a, int *vec_b)
{
    volatile int *va = vec_a;
    int w0;
    int w1;
    int dot;

    w0 = va[0];
    w1 = va[1];
    GTE_CTC2(16, w0);
    GTE_CTC2(17, w1);
    __asm__ volatile (
        ".set noreorder\n\t"
        "lwc2 $4, 0(%0)\n\t"
        "lwc2 $5, 4(%0)\n\t"
        "nop\n\t"
        "nop\n\t"
        "c2 0x4d6012\n\t"
        ".set reorder"
        : : "r"(vec_b)
    );
    GTE_MFC2(9, dot);
    return dot;
}
