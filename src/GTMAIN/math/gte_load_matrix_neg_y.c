#include "hw/gte_inline.h"
void gte_set_rot_neg_y(unsigned int *mat_in)
{
    unsigned int *mat = (unsigned int *)mat_in;
    unsigned int mask = 0xffff0000;
    unsigned int add = 0x10000;
    unsigned int w2 = mat[2];
    unsigned int w1 = mat[1];
    unsigned int w0 = mat[0];
    unsigned int w3 = mat[3];
    unsigned int w4 = mat[4];

    w2 = -w2;
    w1 = (w1 ^ mask) + add;
    if ((w2 & 0xffff) != 0) {
        w2 += add;
    }
    GTE_CTC2(0, w0);
    GTE_CTC2(1, w1);
    GTE_CTC2(2, w2);
    GTE_CTC2(3, w3);
    GTE_CTC2(4, w4);
}

#include "hw/gte_load_clip_planes.inc"
