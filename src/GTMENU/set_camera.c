#include "camera_view.h"
#include "gtmenu_internal.h"

void render_ctx_set_camera(RenderCtx *ctx, CameraView *cam);
void set_camera(RenderCtx *ctx, CameraPose *cam)
{
    int x;
    int y;
    int z;

    render_ctx_set_camera(ctx, cam);
    x = cam->pos[0];
    y = cam->pos[1];
    z = cam->pos[2];
    ctx->cam_pos[0] = x;
    ctx->cam_pos[1] = y;
    ctx->cam_pos[2] = z;
    *(CameraMatBlock *)ctx->cam_mat = cam->view_mat;
}

/* GTE depth cueing: far colour and DQA/DQB, mirrored into the render context. */

typedef struct {
    unsigned char lead_padding[12];
    int far_r;
    int far_g;
    int far_b;
    unsigned char before_dqa_padding[10];
    short dqa;
    int dqb;
} DepthCueContext;

void set_depth_cue(int context, int far_color, int dqa, int dqb)
{
    DepthCueContext *ctx = (DepthCueContext *)context;
    int r;
    int g;
    int b;

    r = far_color << 4 & 0xff0;
    g = (unsigned int)far_color >> 4 & 0xff0;
    b = (unsigned int)far_color >> 0xc & 0xff0;
    __asm__ volatile ("ctc2 %0, $21" : : "r"(r));
    __asm__ volatile ("ctc2 %0, $21" : : "r"(g));
    __asm__ volatile ("ctc2 %0, $21" : : "r"(b));
    __asm__ volatile ("ctc2 %0, $27" : : "r"(dqa));
    __asm__ volatile ("ctc2 %0, $28" : : "r"(dqb));
    ctx->far_r = r;
    ctx->far_g = g;
    ctx->far_b = b;
    ctx->dqa = dqa;
    ctx->dqb = dqb;
}
