#include "gtmain_internal.h"

int setup_level_to_value(int min_val, int max_val, int level, int levels)
{
    int v = min_val + (level * (max_val - min_val)) / (levels - 1);
    if (v < min_val) {
        v = min_val;
    }
    if (v > max_val) {
        v = max_val;
    }
    return v;
}
