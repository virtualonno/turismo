#include "gtos_internal.h"

int keyboard_grid_char(signed char col, signed char row)
{
    int r;
    if (row < 6) {
        int s = row << 4;
        int t;
        t = col + 32;
        r = s + t;
    } else {
        r = -1;
    }
    return r;
}
