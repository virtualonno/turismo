#include "../gtmain_internal.h"

int setup_value_to_level(int min_val, int max_val, int value, int levels)
{
    int max;
    max_val -= min_val;
    value -= min_val;
    if (max_val == 0) {
        return 0;
    }
    max = levels - 1;
    value = (value * max) / max_val;
    if (value < 0) {
        value = 0;
    }
    if (value >= levels) {
        value = max;
    }
    return value;
}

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
