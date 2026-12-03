#include "gt_render.h"
#include "gte_inline.h"
#include "model_lod.h"
#include "psx_hw.h"
#include "gtmenu_internal.h"

/* Picks a model's level of detail: the first level whose distance exceeds the squared
 * distance of pos, scaled by the field of view; -1 when beyond the last. */

int select_model_lod(ModelLodTable *tbl, int *pos, int fov_scale)
{
    int x;
    int y;
    int sum;
    int recip;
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
    MIPS_MFLO(recip);
    sum = x + y;
    sum += fov_scale;
    sum = (int)(((long long)sum * (long long)recip) >> 12);
    for (i = 0; i < count; i++) {
        if (sum < *dist_p) {
            return i;
        }
        dist_p += 2;
    }
    return -1;
}

/* Loads a packed 3x3 matrix into the GTE rotation matrix with its Y row negated. */

void gte_set_rot_neg_y(unsigned int *m)
{
    unsigned int mask = 0xffff0000;
    unsigned int add = 0x10000;
    unsigned int w2 = m[2];
    unsigned int w1 = m[1];
    unsigned int w0 = m[0];
    unsigned int w3 = m[3];
    unsigned int w4 = m[4];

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

/* Scales a 3x3 rotation matrix on the GTE: dst = src * scale, 4.12; dst may be src. */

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
