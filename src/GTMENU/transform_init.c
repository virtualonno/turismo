/* Resets a transform to the origin with an identity rotation. */
#include "gt_crt.h"
#include "car_model_render.h"

void transform_init(PlacementTransform *xf)
{
    crt_memset(xf, 0, sizeof(PlacementTransform));
    xf->m[0][0] = 0x1000;
    xf->m[1][1] = 0x1000;
    xf->m[2][2] = 0x1000;
}
