/* Draws a course block at its lowest detail: only the light flares of its mesh. */
#include "../course_block_types.h"

void draw_course_block_lod(CourseBlockRenderCtx *ctx, CourseBlock *block)
{
    ctx->obj = block;
    ctx->verts = block->main_mesh.verts;
    setup_course_block_matrix((struct CourseBlockCam *)ctx, (struct CourseBlockTarget *)block);
    draw_course_light_flares(ctx, block->main_mesh.flares, block->main_mesh.n_flares);
}
