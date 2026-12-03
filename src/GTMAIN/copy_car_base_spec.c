#include "engine_curve.h"
#include "gt_crt.h"


void *copy_car_base_spec(CarSpec *dst, const void *src)
{
    return crt_memcpy(dst, src, sizeof(CarSpec));
}
