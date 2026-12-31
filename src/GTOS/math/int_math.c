#include "../gtos_internal.h"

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

int min_int(int lhs, int rhs)
{
    int v = lhs;
    if (v < rhs) {
        return v;
    }
    return rhs;
}

int max_int(int lhs, int rhs)
{
    int v = lhs;
    if (rhs < v) {
        return v;
    }
    return rhs;
}
