#include "camera_view.h"
#include "gt_mesh_render.h"

void copy_camera(CopyCameraTarget *ctx, CopyCameraSource *cam);

void set_camera(RenderCtx *ctx, CameraPose *cam)
{
    int x;
    int y;
    int z;

    copy_camera(ctx, cam);
    x = cam->pos[0];
    y = cam->pos[1];
    z = cam->pos[2];
    ctx->cam_pos[0] = x;
    ctx->cam_pos[1] = y;
    ctx->cam_pos[2] = z;
    *(CameraMatBlock *)ctx->cam_mat = cam->view_mat;
}
