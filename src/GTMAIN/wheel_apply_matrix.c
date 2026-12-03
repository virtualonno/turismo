#include "gte_inline.h"
#include "car_model_render.h"
#include "vector_math.h"
#include "gtmain_internal.h"

void matrix_mul(short *, void *, void *);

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
    matrix_mul(dst, ctx->body.mat, dst);
}

void wheel_world_pos(WheelTransformCtx *ctx, int x, int y, int z)
{
    int bx, by, bz;
    x <<= 4;
    y <<= 4;
    z <<= 4;
    ctx->wheel.pos[1] = y;
    ctx->wheel.pos[0] = x;
    ctx->wheel.pos[2] = z;
    rotate_vector_long(ctx->wheel.pos, ctx->body.mat, ctx->wheel.pos);
    x = ctx->wheel.pos[0];
    y = ctx->wheel.pos[1];
    z = ctx->wheel.pos[2];
    bx = ctx->body.pos[0];
    by = ctx->body.pos[1];
    bz = ctx->body.pos[2];
    ctx->wheel.pos[0] = bx + x;
    ctx->wheel.pos[1] = by + y;
    ctx->wheel.pos[2] = bz + z;
}
