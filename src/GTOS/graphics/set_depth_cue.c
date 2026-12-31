#include "camera/camera_view.h"
#include "hw/gte_inline.h"

/* GTE depth cueing: far colour and DQA/DQB, mirrored into the render context. */
void set_depth_cue(RenderCtx *ctx, int far_color, int dqa, int dqb)
{
    int r;
    int g;
    int b;

    r = far_color << 4 & 0xff0;
    g = (unsigned int)far_color >> 4 & 0xff0;
    b = (unsigned int)far_color >> 0xc & 0xff0;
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
