#include "gtos_internal.h"

/* NeGcon calibration: keeps the steering centre inside [lo, hi] and the dead zone and
   maximum offset within the room left on either side of it. */

void negcon_clamp_steer_range(int *center, int *dead_zone, int *max_offset, int lo, int hi)
{
    int room;

    if (*center < lo) {
        *center = lo;
    }
    if (hi < *center) {
        *center = hi;
    }
    room = min_int(*center - lo, hi - *center);
    if (room < *dead_zone) {
        *dead_zone = room;
    }
    if (room < *max_offset) {
        *max_offset = room;
    }
}

void menu_play_sfx(int index);

int step_clamped_value(int n, int lo, int hi, int left, int right)
{
    if (left) {
        menu_play_sfx(0);
        --n;
        if (n < lo)
            n = lo;
    }
    if (right) {
        menu_play_sfx(0);
        ++n;
        if (hi < n)
            n = hi;
    }
    return n;
}
