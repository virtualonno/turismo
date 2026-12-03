/* Picks a model's level of detail: the first level whose distance exceeds the squared
 * distance of pos, scaled by the field of view; -1 when beyond the last. */
#include "model_lod.h"
#include "psx_hw.h"
#include "gte_inline.h"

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
