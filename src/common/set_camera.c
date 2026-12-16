#include "camera_view.h"
#include "gt_mesh_render.h"
#include "gte_inline.h"
#include "copy_camera.h"


void set_camera(RenderCtx *ctx, CameraPose *cam)
{
    int x;
    int y;
    int z;

    copy_camera((CopyCameraTarget *)ctx, (CopyCameraSource *)cam);
    x = cam->pos[0];
    y = cam->pos[1];
    z = cam->pos[2];
    ctx->cam_pos[0] = x;
    ctx->cam_pos[1] = y;
    ctx->cam_pos[2] = z;
    *(CameraMatBlock *)ctx->cam_mat.m = cam->view_mat;
}

/* GTE depth cueing: far colour and DQA/DQB, mirrored into the render context. */
void set_depth_cue(RenderCtx *ctx, int far_color, int dqa, int dqb)
{
    int r;
    int g;
    int b;

    r = (far_color << 4) & 0xff0;
    g = ((unsigned int)far_color >> 4) & 0xff0;
    b = ((unsigned int)far_color >> 0xc) & 0xff0;
    GTE_CTC2(21, r);
    GTE_CTC2(21, g);
    GTE_CTC2(21, b);
    GTE_CTC2(27, dqa);
    GTE_CTC2(28, dqb);
    ctx->far_r = r;
    ctx->far_g = g;
    ctx->far_b = b;
    ctx->dqa = dqa;
    ctx->dqb = dqb;
}
