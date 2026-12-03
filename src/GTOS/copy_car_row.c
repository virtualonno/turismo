/* Copies a car's database row into its parameter block. */
#include "engine_curve.h"
#include "gt_crt.h"


void *copy_car_row(CarSpec *car, const void *row)
{
    return crt_memcpy(car, row, sizeof(CarSpec));
}
