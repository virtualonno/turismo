void gte_set_rot_neg_y(void *mat_in)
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
    __asm__ volatile ("ctc2 %0, $0" : : "r"(w0));
    __asm__ volatile ("ctc2 %0, $1" : : "r"(w1));
    __asm__ volatile ("ctc2 %0, $2" : : "r"(w2));
    __asm__ volatile ("ctc2 %0, $3" : : "r"(w3));
    __asm__ volatile ("ctc2 %0, $4" : : "r"(w4));
}

#include "gte_load_clip_planes.inc"
