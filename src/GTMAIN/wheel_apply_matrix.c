#include "gte_inline.h"
#include "car_model_render.h"

void gtmain_matrix_mul(short *, short *, short *);

void wheel_apply_matrix(WheelTransformCtx *ctx, int aspect)
{
    short *dst = ctx->wheel.mat;
    int v2 = ctx->wheel.mat[2];
    int v5 = ctx->wheel.mat[5];
    int v8 = ctx->wheel.mat[8];

    __asm__ volatile (
        ".set noreorder\n\t"
        "mtc2 %0, $8\n\t"
        "mtc2 %1, $9\n\t"
        "mtc2 %2, $10\n\t"
        "mtc2 %3, $11\n\t"
        ".set reorder"
        : : "r"(aspect), "r"(v2), "r"(v5), "r"(v8));
    GTE_GPF12();
    __asm__ volatile (
        "mfc2 %0, $9\n\t"
        "mfc2 %1, $10\n\t"
        "mfc2 %2, $11"
        : "=r"(v2), "=r"(v5), "=r"(v8));
    ctx->wheel.mat[2] = v2;
    ctx->wheel.mat[5] = v5;
    ctx->wheel.mat[8] = v8;
    gtmain_matrix_mul(dst, ctx->body.mat, dst);
}
asm("\t.globl\twheel_apply_aspect\nwheel_apply_aspect = wheel_apply_matrix\n");
