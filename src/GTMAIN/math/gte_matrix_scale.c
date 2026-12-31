#include <sys/types.h>
#include <libgte.h>
#include "graphics/gt_render.h"
#include "hw/gte_inline.h"
#include "render/render_decls.h"
#include "hw/psx_intrinsics.h"
#include "math/matrix_helpers.h"

typedef struct MatrixWords {
    int w[5];
} MatrixWords;

typedef struct ScaleWords {
    int xy;
    int z;
} ScaleWords;

void matrix_scale_vec(MATRIX *dst, MATRIX *src, SVECTOR *scale)
{
    MatrixWords *dst_w = (MatrixWords *)dst;
    MatrixWords *src_w = (MatrixWords *)src;
    ScaleWords *scale_w = (ScaleWords *)scale;
    int factor;
    int w0, w1, w2, w3;
    int scale_z;
    int high;
    int middle;
    int m12;

    factor = scale_w->xy;
    w0 = src_w->w[0];
    w1 = src_w->w[1];
    high = w0 >> 16;
    GTE_MTC2_4(8, factor, 9, w0, 10, high, 11, w1);
    w1 >>= 16;
    factor >>= 16;
    GTE_GPF12();

    w2 = src_w->w[2];
    w3 = src_w->w[3];
    high = w2 >> 16;
    GTE_SWC2_V(9, dst_w->w[0]);
    GTE_MFC2(10, middle);
    GTE_SWC2_V(11, dst_w->w[1]);
    GTE_MTC2_4(8, factor, 9, w1, 10, w2, 11, high);
    dst->m[0][1] = middle;
    scale_z = scale_w->z;
    GTE_GPF12();

    high = w3 >> 16;
    src = (MATRIX *)src_w->w[4];
    GTE_MFC2(9, middle);
    GTE_SWC2_V(10, dst_w->w[2]);
    GTE_MFC2(11, m12);
    GTE_MTC2_4(8, scale_z, 9, w3, 10, high, 11, src);
    dst->m[1][0] = middle;
    dst->m[1][2] = m12;
    GTE_GPF12();

    GTE_SWC2_V(9, dst_w->w[3]);
    GTE_MFC2(10, middle);
    GTE_SWC2_V(11, dst_w->w[4]);
    dst->m[2][1] = middle;
}

/* Level of detail: index of the first table entry farther than the scaled squared distance of pos, or -1. */

int select_lod(ModelLodTable *tbl, int *pos, int fov_scale)
{
    int x;
    int y;
    int sum;
    int scale;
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
    GTE_MTC2_3(9, x, 10, y, 11, fov_scale);
    GTE_SQR0();
    dist_p = &tbl->lods[0].dist;
    count = tbl->count;
    GTE_MFC2_3(25, x, 26, y, 27, fov_scale);
    MIPS_MFLO(scale);
    sum = x + y;
    sum += fov_scale;
    sum = (int)(((long long)sum * (long long)scale) >> 12);
    for (i = 0; i < count; i++) {
        if (sum < *dist_p) {
            return i;
        }
        dist_p += 2;
    }
    return -1;
}

/* Matrix library: dst = src scaled by the 4.12 factor scale on the GTE; dst may be src. */

#include "math/matrix_scale.inc"
