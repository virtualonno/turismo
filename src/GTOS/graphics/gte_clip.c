#include "camera/camera_view.h"
#include "../gtos_internal.h"
#include "hw/gte_inline.h"

/* Render context: loads mat with its second row negated into COP2 and stores the read-back rotation as ctx->mv_mat. */

void set_mv_matrix_neg_y(RenderCtx *ctx, unsigned int *mat)
{
    int rxx_rxy;
    int rxz_ryx;
    int ryy_ryz;
    int rzx_rzy;
    int rzz;

    gte_set_rot_neg_y(mat);
    GTE_CFC2(0, rxx_rxy);
    GTE_CFC2(1, rxz_ryx);
    ctx->mv_mat[0] = rxx_rxy;
    GTE_CFC2(2, ryy_ryz);
    ctx->mv_mat[1] = rxz_ryx;
    GTE_CFC2(3, rzx_rzy);
    ctx->mv_mat[2] = ryy_ryz;
    GTE_CFC2(4, rzz);
    ctx->mv_mat[3] = rzx_rzy;
    ctx->mv_mat[4] = rzz;
}

#include "hw/gte_load_clip_planes.inc"
