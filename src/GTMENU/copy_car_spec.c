/* Copies a whole car spec record; build_tuned_car_spec uses it for a part that replaces the spec. */
#include "engine_curve.h"
#include "gt_crt.h"


void *copy_car_spec(CarSpec *dst, const void *src)
{
    return crt_memcpy(dst, src, sizeof(CarSpec));
}
