#include "render/model.h"

/* Scales a car model's Z bounds by the model's shift into the half extents the
 * race keeps for the car. */
#include "../gtmain_internal.h"

typedef struct CarHalfExtentsOut {
    short lead[4];
    short max_z;
    short min_z;
} CarHalfExtentsOut;

void car_model_half_extents(char *model, char *out)
{
    CarHalfExtentsOut *dst = (CarHalfExtentsOut *)out;
    struct Model *bounds;
    int shift;
    int min_z;
    int max_z;
    if (model != 0) {
        bounds = (struct Model *)((struct CarSlotData *)model)->size;
        shift = bounds->shift;
        min_z = bounds->bbox_min.vz;
        max_z = bounds->bbox_max.vz;
        shift -= 16;
        if (shift >= 0) {
            min_z <<= shift;
            max_z <<= shift;
        } else {
            shift = -shift;
            min_z >>= shift;
            max_z >>= shift;
        }
        min_z = -min_z;
        min_z = (unsigned int)(min_z * 125) >> 9;
        max_z = (unsigned int)(max_z * 125) >> 9;
        dst->max_z = max_z;
        dst->min_z = min_z;
    }
}
