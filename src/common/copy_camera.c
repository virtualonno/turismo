/* Camera: copy a camera's matrices, screen centre, distance and size into the render context. */
#include "gt_mesh_render.h"
#include "copy_camera.h"


void copy_camera(CopyCameraTarget *ctx, CopyCameraSource *cam)
{
    int w0;
    int w1;

    ctx->src = cam;
    w0 = cam->m1[0]; w1 = cam->m1[1];
    ctx->m1[0] = w0; w0 = cam->m1[2];
    ctx->m1[1] = w1; w1 = cam->m1[3];
    ctx->m1[2] = w0; w0 = cam->m1[4];
    ctx->m1[3] = w1; ctx->m1[4] = w0;
    w0 = cam->m2[0]; w1 = cam->m2[1];
    ctx->m2[0] = w0; w0 = cam->m2[2];
    ctx->m2[1] = w1; w1 = cam->m2[3];
    ctx->m2[2] = w0; w0 = cam->m2[4];
    ctx->m2[3] = w1; ctx->m2[4] = w0;
    w0 = cam->near_z; w1 = cam->far_z;
    /* kept: loop-note boundary stops GCC 2.7.2 sched1 from reordering sll ahead of near_z store. */
    do {
        ctx->near_z = w0; ctx->far_z = w1;
    } while (0);
    w0 = cam->center_x; w1 = cam->center_y;
    w0 <<= 16;
    ctx->screen_center_x = w0;
    w1 <<= 16;
    ctx->screen_center_y = w1;
    w1 = cam->proj_dist; w0 = cam->viewport_w;
    ctx->proj_dist = w1; w1 = cam->viewport_h;
    ctx->viewport_w = w0; ctx->viewport_h = w1;
}
