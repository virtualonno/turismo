#include "camera_view.h"
#include "gt_mesh_render.h"

void copy_camera(CopyCameraTarget *ctx, CopyCameraSource *cam);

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
    {
        int m0 = cam->view_mat.word[0];
        int m1 = cam->view_mat.word[1];
        int m2 = cam->view_mat.word[2];
        int m3 = cam->view_mat.word[3];
        ((int *)ctx->cam_mat.m)[0] = m0;
        ((int *)ctx->cam_mat.m)[1] = m1;
        ((int *)ctx->cam_mat.m)[2] = m2;
        ((int *)ctx->cam_mat.m)[3] = m3;
        ((int *)ctx->cam_mat.m)[4] = cam->view_mat.word[4];
    }
}
