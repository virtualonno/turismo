#include "hw/gte_inline.h"
#include "car/car_model_render.h"
#include "../gtmenu_internal.h"

void wheel_build_matrix(WheelTransformCtx *ctx, int aspect)
{
    short *dst = ctx->wheel.mat;
    int x = ctx->wheel.mat[2];
    int y = ctx->wheel.mat[5];
    int z = ctx->wheel.mat[8];

    GTE_MTC2_4(8, aspect, 9, x, 10, y, 11, z);
    GTE_GPF12();
    GTE_MFC2_3(9, x, 10, y, 11, z);
    ctx->wheel.mat[2] = x;
    ctx->wheel.mat[5] = y;
    ctx->wheel.mat[8] = z;
    matrix_mul(dst, ctx->body.mat, dst);
}

void wheel_transform_pos(WheelTransformCtx *ctx, int x, int y, int z)
{
#include "physics/wheel_world_pos.inc"
}
