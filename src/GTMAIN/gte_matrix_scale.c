#include <sys/types.h>
#include <libgte.h>
#include "gt_render.h"
#include "gte_inline.h"
#include "model_lod.h"
#include "psx_hw.h"

typedef struct {
    int w[5];
} MatrixWords;

typedef struct {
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

    w2 = src_w->w[2];
    w3 = src_w->w[3];
    high = w2 >> 16;
    GTE_SWC2_V(9, dst_w->w[0]);
    GTE_MFC2(10, middle);
    GTE_SWC2_V(11, dst_w->w[1]);
    __asm__ volatile (
        ".set noreorder\n\t"
        "mtc2 %0, $8\n\t"
        "mtc2 %1, $9\n\t"
        "mtc2 %2, $10\n\t"
        "mtc2 %3, $11\n\t"
        ".set reorder"
        : : "r"(factor), "r"(w1), "r"(w2), "r"(high));
    dst->m[0][1] = middle;
    scale_z = scale_w->z;
    GTE_GPF12();

    high = w3 >> 16;
    src = (MATRIX *)src_w->w[4];
    GTE_MFC2(9, middle);
    GTE_SWC2_V(10, dst_w->w[2]);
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
    __asm__ volatile (
        ".set noreorder\n\t"
        "mtc2 %0, $9\n\t"
        "mtc2 %1, $10\n\t"
        "mtc2 %2, $11\n\t"
        ".set reorder"
        : : "r"(x), "r"(y), "r"(fov_scale)
    );
    GTE_SQR0();
    dist_p = &tbl->lods[0].dist;
    count = tbl->count;
    __asm__ volatile (
        ".set noreorder\n\t"
        "mfc2 %0, $25\n\t"
        "mfc2 %1, $26\n\t"
        "mfc2 %2, $27\n\t"
        ".set reorder"
        : "=r"(x), "=r"(y), "=r"(fov_scale)
    );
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

void matrix_scale(short *dst, int *src, int scale)
{
    unsigned int s;
    int r0, r1, r2;

    s = scale & 0xffff;
    {
        volatile unsigned int *m = (volatile unsigned int *)src;
        unsigned int m0, m1;

        m0 = m[0];
        m1 = m[1];
        __asm__ volatile ("ctc2 %0, $0" : : "r"(m0));
        m0 = m[2];
        __asm__ volatile ("ctc2 %0, $1" : : "r"(m1));
        m1 = m[3];
        __asm__ volatile ("ctc2 %0, $2" : : "r"(m0));
        m0 = m[4];
        __asm__ volatile ("ctc2 %0, $3" : : "r"(m1));
        __asm__ volatile (".set noreorder\n\tctc2 %0, $4\n\t.set reorder" : : "r"(m0));
    }

    __asm__ volatile ("mtc2 %0, $0" : : "r"(s));
    __asm__ volatile ("mtc2 %0, $1" : : "r"(0));
    GTE_RTV0();

    __asm__ volatile (".set noreorder; mtc2 %0, $4; mtc2 %1, $5; .set reorder"
                      : : "r"(0), "r"(s));
    __asm__ volatile (".set noreorder; mtc2 %0, $2; mtc2 %1, $3; .set reorder"
                      : : "r"(s << 16), "r"(0));

    GTE_MFC2(9, r0);
    GTE_MFC2(10, r1);
    GTE_MFC2(11, r2);
    __asm__ volatile ("nop; nop; c2 0x48e012");
    dst[0] = r0;
    dst[3] = r1;
    dst[6] = r2;

    GTE_MFC2(9, r0);
    GTE_MFC2(10, r1);
    GTE_MFC2(11, r2);
    __asm__ volatile ("nop; nop; c2 0x496012");
    dst[1] = r0;
    dst[4] = r1;
    dst[7] = r2;

    GTE_MFC2(9, r0);
    GTE_MFC2(10, r1);
    GTE_MFC2(11, r2);
    dst[2] = r0;
    dst[5] = r1;
    dst[8] = r2;
}
