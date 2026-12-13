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

#include "gte_load_clip_planes.inc"
