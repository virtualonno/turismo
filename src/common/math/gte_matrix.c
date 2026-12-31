#include "graphics/gt_render.h"
#include "hw/gte_inline.h"
#include "render/render_decls.h"
#include "hw/psx_intrinsics.h"

/* Level of detail: index of the first table entry farther than the scaled squared distance of pos, or -1. */

int select_lod(ModelLodTable *tbl, int *pos, int fov_scale)
{
    int x;
    int y;
    int sum;
    int inv;
    int i;
    int count;
    int *dist_p;

    fov_scale >>= 4;
    MIPS_DIV_START(0x01000000, fov_scale);
    x = pos[0];
    y = pos[1];
    fov_scale = pos[2];
    x >>= 14;
    y >>= 14;
    fov_scale >>= 14;
    GTE_MTC2(9, x);
    GTE_MTC2(10, y);
    GTE_MTC2(11, fov_scale);
    GTE_SQR0();
    dist_p = &tbl->lods[0].dist;
    count = tbl->count;
    GTE_MFC2(25, x);
    GTE_MFC2(26, y);
    GTE_MFC2(27, fov_scale);
    MIPS_MFLO(inv);
    sum = x + y;
    sum += fov_scale;
    sum = (int)(((long long)sum * (long long)inv) >> 12);
    for (i = 0; i < count; i++) {
        if (sum < *dist_p) {
            return i;
        }
        dist_p += 2;
    }
    return -1;
}

/* Matrix library: loads the GTE rotation matrix from a packed MATRIX with its second row negated. */

void gte_set_rot_neg_y(unsigned int *mat)
{
    unsigned int *m = (unsigned int *)mat;
    unsigned int mask = 0xffff0000;
    unsigned int one = 0x10000;
    unsigned int w2 = m[2];
    unsigned int w1 = m[1];
    unsigned int w0 = m[0];
    unsigned int w3 = m[3];
    unsigned int w4 = m[4];

    w2 = -w2;
    w1 = (w1 ^ mask) + one;
    if ((w2 & 0xffff) != 0) {
        w2 += one;
    }
    GTE_CTC2(0, w0);
    GTE_CTC2(1, w1);
    GTE_CTC2(2, w2);
    GTE_CTC2(3, w3);
    GTE_CTC2(4, w4);
}

/* Matrix library: dst = src scaled by the 4.12 factor scale on the GTE; dst may be src. */

#include "math/matrix_scale.inc"
