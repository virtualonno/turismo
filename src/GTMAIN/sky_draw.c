#include "gtmain_internal.h"

typedef struct SkyRenderScratch {
    unsigned char pad_0[0x304];
    int drawBuf;
} SkyRenderScratch;

struct SkyMeshScratch;
void draw_sky_backdrop(struct SkyMeshScratch *);
void draw_sky_mesh(struct SkyMeshScratch *, int);

void draw_sky(SkyRenderScratch *ctx, int drawBuf, int view)
{
    int idx;

    ctx->drawBuf = drawBuf;
    idx = view - 1;
    if (view == 0) {
        idx = g_gtmain_front_buffer_idx;
    }
    draw_sky_mesh(ctx, idx);
    draw_sky_backdrop(ctx);
}
