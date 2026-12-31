/* Camera: copy a camera's matrices, screen centre, distance and size into the render context. */
#include "camera/camera_view.h"


void copy_camera(RenderCtx *ctx, CameraView *cam)
{
    int w0;
    int w1;

    ctx->camera = cam;
    w0 = cam->light_mat[0]; w1 = cam->light_mat[1];
    ctx->light_mat[0] = w0; w0 = cam->light_mat[2];
    ctx->light_mat[1] = w1; w1 = cam->light_mat[3];
    ctx->light_mat[2] = w0; w0 = cam->light_mat[4];
    ctx->light_mat[3] = w1; ctx->light_mat[4] = w0;
    w0 = cam->color_mat[0]; w1 = cam->color_mat[1];
    ctx->color_mat[0] = w0; w0 = cam->color_mat[2];
    ctx->color_mat[1] = w1; w1 = cam->color_mat[3];
    ctx->color_mat[2] = w0; w0 = cam->color_mat[4];
    ctx->color_mat[3] = w1; ctx->color_mat[4] = w0;
    w0 = cam->near_z; w1 = cam->far_z;
    /* kept: loop-note boundary stops GCC 2.7.2 sched1 from reordering sll ahead of near_z store. */
    do {
        ctx->near_z = w0; ctx->far_z = w1;
    } while (0);
    w0 = cam->cx; w1 = cam->cy;
    w0 <<= 16;
    ctx->cx = w0;
    w1 <<= 16;
    ctx->cy = w1;
    w1 = cam->dist; w0 = cam->w;
    ctx->dist = w1; w1 = cam->h;
    ctx->w = w0; ctx->h = w1;
}
