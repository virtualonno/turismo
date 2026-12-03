#include "gtmain_internal.h"

int short_vector_dot(int *vec_a, int *vec_b)
{
    volatile int *va = vec_a;
    int w0;
    int w1;
    int dot;

    w0 = va[0];
    w1 = va[1];
    __asm__ volatile ("ctc2 %0, $16" : : "r"(w0));
    __asm__ volatile ("ctc2 %0, $17" : : "r"(w1));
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
    __asm__ volatile ("mfc2 %0, $9" : "=r"(dot));
    return dot;
}
