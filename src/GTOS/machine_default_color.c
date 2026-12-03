#include "gtos_internal.h"

int machine_default_color(int color_count, int color_idx, int from_start)
{
    int t = color_idx;
    if (from_start != 0) {
        if (color_idx >= color_count) {
            color_idx = color_count - 1;
        }
    } else {
        t++;
        color_idx = color_count - t;
        if (color_idx < 0) {
            color_idx = 0;
        }
    }
    return color_idx;
}
