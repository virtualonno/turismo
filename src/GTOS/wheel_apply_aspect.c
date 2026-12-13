#include "gte_inline.h"
#include "car_model_render.h"
#include "gtos_internal.h"

#include "wheel_apply_matrix.inc"

void wheel_world_pos(WheelTransformCtx *ctx, int x, int y, int z)
{
#include "wheel_world_pos.inc"
}
