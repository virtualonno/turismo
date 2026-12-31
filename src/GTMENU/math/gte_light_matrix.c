#include "camera/camera_view.h"
#include "hw/gte_inline.h"
#include "../gtmenu_internal.h"

#include "math/set_mv_matrix_neg_y.h"

/* Loads a context's model matrix into the GTE with its Y row negated, and keeps the
 * negated matrix as the context's model matrix. */

void set_mv_matrix_neg_y(RenderCtx *ctx, unsigned int *m)
{
    gt_set_mv_matrix_neg_y_inline(ctx, m);
}

/* Loads a render context's light matrix and light colour matrix into the GTE. */

void gte_load_clip_planes(unsigned int *ctx)
{
    const unsigned int *p = (const unsigned int *)ctx;

    GTE_LOAD_MAT5(p + 29, 8, 9, 10, 11, 12);
    GTE_LOAD_MAT5(p + 34, 16, 17, 18, 19, 20);
}
