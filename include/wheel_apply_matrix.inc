void wheel_apply_matrix(WheelTransformCtx *ctx, int aspect)
{
    short *dst = ctx->wheel.mat;
    int col2_x = ctx->wheel.mat[2];
    int col2_y = ctx->wheel.mat[5];
    int col2_z = ctx->wheel.mat[8];

    __asm__ volatile (
        ".set noreorder\n\t"
        "mtc2 %0, $8\n\t"
        "mtc2 %1, $9\n\t"
        "mtc2 %2, $10\n\t"
        "mtc2 %3, $11\n\t"
        ".set reorder"
        : : "r"(aspect), "r"(col2_x), "r"(col2_y), "r"(col2_z));
    GTE_GPF12();
    __asm__ volatile (
        "mfc2 %0, $9\n\t"
        "mfc2 %1, $10\n\t"
        "mfc2 %2, $11"
        : "=r"(col2_x), "=r"(col2_y), "=r"(col2_z));
    ctx->wheel.mat[2] = col2_x;
    ctx->wheel.mat[5] = col2_y;
    ctx->wheel.mat[8] = col2_z;
    matrix_mul(dst, ctx->body.mat, dst);
}
