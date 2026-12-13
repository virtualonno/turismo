#include "gte_inline.h"
#include "car_model_render.h"
#include "gtmenu_internal.h"

void wheel_build_matrix(WheelTransformCtx *ctx, int aspect)
{
    short *dst = ctx->wheel.mat;
    int x = ctx->wheel.mat[2];
    int y = ctx->wheel.mat[5];
    int z = ctx->wheel.mat[8];

    __asm__ volatile (
        ".set push; .set noreorder\n\t"
        "mtc2 %0, $8\n\t"
        "mtc2 %1, $9\n\t"
        "mtc2 %2, $10\n\t"
        "mtc2 %3, $11\n\t"
        ".set pop"
        : : "r"(aspect), "r"(x), "r"(y), "r"(z));
    GTE_GPF12();
    __asm__ volatile (
        ".set push; .set noreorder\n\t"
        "mfc2 %0, $9\n\t"
        "mfc2 %1, $10\n\t"
        "mfc2 %2, $11\n\t"
        ".set pop"
        : "=r"(x), "=r"(y), "=r"(z));
    ctx->wheel.mat[2] = x;
    ctx->wheel.mat[5] = y;
    ctx->wheel.mat[8] = z;
    matrix_mul(dst, ctx->body.mat, dst);
}

void wheel_transform_pos(WheelTransformCtx *ctx, int x, int y, int z)
{
#include "wheel_world_pos.inc"
}
