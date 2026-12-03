#include "gtos_internal.h"

int min_int(int lhs, int rhs)
{
    int v = lhs;
    if (v < rhs) {
        return v;
    }
    return rhs;
}
