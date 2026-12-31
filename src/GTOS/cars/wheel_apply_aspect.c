#include "hw/gte_inline.h"
#include "car/car_model_render.h"
#include "../gtos_internal.h"

#include "physics/wheel_apply_matrix.inc"

void wheel_world_pos(WheelTransformCtx *ctx, int x, int y, int z)
{
#include "physics/wheel_world_pos.inc"
}
