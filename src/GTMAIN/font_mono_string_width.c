#include "gt_crt.h"
#include "race_font.h"

static int font_mono_string_width(int mode, const char *str)
{
    int mult;

    switch (mode) {
    case RACE_FONT_6:
        mult = 6;
        break;
    case RACE_FONT_8:
        mult = 8;
        break;
    case RACE_FONT_12:
        mult = 12;
        break;
    case RACE_FONT_24:
        mult = 24;
        break;
    default:
        return 0;
    }
    return crt_strlen(str) * mult;
}
