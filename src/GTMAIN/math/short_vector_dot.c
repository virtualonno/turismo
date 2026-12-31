#include "../gtmain_internal.h"
#include "hw/gte_inline.h"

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
    GTE_LWC2_OFF(4, 0, vec_b);
    GTE_LWC2_OFF(5, 4, vec_b);
    GTE_CMD(0x4d6012);
    GTE_MFC2(9, dot);
    return dot;
}
