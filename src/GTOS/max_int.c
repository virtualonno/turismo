#include "gtos_internal.h"

int max_int(int lhs, int rhs)
{
    int v = lhs;
    if (rhs < v) {
        return v;
    }
    return rhs;
}
