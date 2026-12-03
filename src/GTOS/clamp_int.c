#include "gtos_internal.h"

int clamp_int(int val, int lo, int hi)
{
    if (val < lo) {
        return lo;
    }
    if (hi < val) {
        return hi;
    }
    return val;
}
