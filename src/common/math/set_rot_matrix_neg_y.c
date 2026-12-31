/* Loads the GTE rotation matrix (control registers 0-4) from a packed MATRIX
   with its second row negated. */
#include "hw/gte_inline.h"
#include "math/math_decls.h"
void set_rot_matrix_neg_y(unsigned int *m)
{
    unsigned int w1 = m[1];
    unsigned int w2;
    unsigned int hi;
    unsigned int lo;

    GTE_CTC2(0, m[0]);
    w1 ^= 0xffff0000;
    w1 += 0x10000;
    GTE_CTC2(1, w1);
    w2 = m[2];
    hi = (-(w2 >> 16)) << 16;
    lo = w2;
    w2 = w2 & 0xffff;
    w2 = (-w2) & 0xffff;
    lo = w2 | hi;
    GTE_CTC2(2, lo);
    w1 = m[4];
    GTE_CTC2(3, m[3]);
    GTE_CTC2(4, w1);
}
