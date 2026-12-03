#include "gt_crt.h"

enum {
    GTOS_MONO_FONT_6PX = 0,
    GTOS_MONO_FONT_8PX = 1,
    GTOS_MONO_FONT_12PX = 2,
    GTOS_MONO_FONT_24PX = 3
};

static int font_mono_width(int font_size, const char *str)
{
    int mult;

    switch (font_size) {
    case GTOS_MONO_FONT_6PX:
        mult = 6;
        break;
    case GTOS_MONO_FONT_8PX:
        mult = 8;
        break;
    case GTOS_MONO_FONT_12PX:
        mult = 12;
        break;
    case GTOS_MONO_FONT_24PX:
        mult = 24;
        break;
    default:
        return 0;
    }
    return crt_strlen(str) * mult;
}
