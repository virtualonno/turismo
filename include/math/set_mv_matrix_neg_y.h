#ifndef SET_MV_MATRIX_NEG_Y_H
#define SET_MV_MATRIX_NEG_Y_H

#include "camera/camera_view.h"

extern void gte_set_rot_neg_y(unsigned int *mat);

static inline void gt_set_mv_matrix_neg_y_inline(RenderCtx *ctx, unsigned int *m)
{
    int w0;
    int w1;
    int w2;
    int w3;
    int w4;

    gte_set_rot_neg_y(m);
    __asm__ volatile ("cfc2 %0, $0" : "=r"(w0));
    __asm__ volatile ("cfc2 %0, $1" : "=r"(w1));
    ctx->mv_mat[0] = w0;
    __asm__ volatile ("cfc2 %0, $2" : "=r"(w2));
    ctx->mv_mat[1] = w1;
    __asm__ volatile ("cfc2 %0, $3" : "=r"(w3));
    ctx->mv_mat[2] = w2;
    __asm__ volatile ("cfc2 %0, $4" : "=r"(w4));
    ctx->mv_mat[3] = w3;
    ctx->mv_mat[4] = w4;
}


void set_mv_matrix_neg_y(RenderCtx *ctx, unsigned int *m);

#endif
