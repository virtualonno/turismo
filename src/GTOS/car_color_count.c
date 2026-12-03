#include "car_color.h"
#include "gtos_internal.h"

extern int g_gtos_sysdat_car_colors;

int car_color_count(int car)
{
    return ((struct CarColorTable *)phalf_list_skip(g_gtos_sysdat_car_colors, car))->count;
}
