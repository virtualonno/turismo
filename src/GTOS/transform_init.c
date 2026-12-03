/* Resets a transform to no translation, no rotation and an identity matrix. */
#include "gt_crt.h"
#include "car_model_render.h"
#include "gtos_internal.h"


void transform_init(void *xf_ptr)
{
    PlacementTransform *xf = (PlacementTransform *)xf_ptr;
    crt_memset(xf, 0, sizeof *xf);
    xf->m[0][0] = 0x1000;
    xf->m[1][1] = 0x1000;
    xf->m[2][2] = 0x1000;
}
