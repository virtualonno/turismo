#include "../system_dat.h"
#include "car/car_decls.h"
#include "../gtos_internal.h"

int car_color_count(int car)
{
    return ((struct CarColorTable *)phalf_list_skip(GTOS_SYSTEM_DAT->car_colors, car))->count;
}
