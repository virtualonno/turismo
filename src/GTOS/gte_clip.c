#include "camera_view.h"
#include "gtos_internal.h"

/* Render context: loads mat with its second row negated into COP2 and stores the read-back rotation as ctx->mv_mat. */

void set_mv_matrix_neg_y(RenderCtx *ctx, short *mat)
{
    int rxx_rxy;
    int rxz_ryx;
    int ryy_ryz;
    int rzx_rzy;
    int rzz;

    gte_set_rot_neg_y(mat);
    __asm__ volatile ("cfc2 %0, $0" : "=r"(rxx_rxy));
    __asm__ volatile ("cfc2 %0, $1" : "=r"(rxz_ryx));
    ctx->mv_mat[0] = rxx_rxy;
    __asm__ volatile ("cfc2 %0, $2" : "=r"(ryy_ryz));
    ctx->mv_mat[1] = rxz_ryx;
    __asm__ volatile ("cfc2 %0, $3" : "=r"(rzx_rzy));
    ctx->mv_mat[2] = ryy_ryz;
    __asm__ volatile ("cfc2 %0, $4" : "=r"(rzz));
    ctx->mv_mat[3] = rzx_rzy;
    ctx->mv_mat[4] = rzz;
}

void gte_load_clip_planes(unsigned int *ctx)
{
    volatile unsigned int *p = ctx;
    unsigned int w0, w1;

    w0 = p[29];
    w1 = p[30];
    __asm__ volatile ("ctc2 %0, $8" : : "r"(w0));
    w0 = p[31];
    __asm__ volatile ("ctc2 %0, $9" : : "r"(w1));
    w1 = p[32];
    __asm__ volatile ("ctc2 %0, $10" : : "r"(w0));
    w0 = p[33];
    __asm__ volatile ("ctc2 %0, $11" : : "r"(w1));
    __asm__ volatile ("ctc2 %0, $12" : : "r"(w0));

    w0 = p[34];
    w1 = p[35];
    __asm__ volatile ("ctc2 %0, $16" : : "r"(w0));
    w0 = p[36];
    __asm__ volatile ("ctc2 %0, $17" : : "r"(w1));
    w1 = p[37];
    __asm__ volatile ("ctc2 %0, $18" : : "r"(w0));
    w0 = p[38];
    __asm__ volatile ("ctc2 %0, $19" : : "r"(w1));
    __asm__ volatile ("ctc2 %0, $20" : : "r"(w0));
}
