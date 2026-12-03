#include <strings.h>
#include "gtmenu_internal.h"

int menu_font_line_height(int font_id)
{
    if (!(font_id != 1)) {
        return 0x18;
    }
    if (font_id == 0) {
        return 0x10;
    } else if (font_id == 2) {
        return 0x12;
    } else {
        return 0 - (unsigned char)((font_id ^ 3) == 0) & 0x12;
    }
}


enum {
    MF_MONO_FONT_16 = 0,
    MF_MONO_FONT_24 = 1,
    MF_MONO_FONT_18_A = 2,
    MF_MONO_FONT_18_B = 3
};

static int menu_font_mono_width(int mode, const char *str)
{
    int scale;

    switch (mode) {
    case MF_MONO_FONT_16:
        scale = 16;
        break;
    case MF_MONO_FONT_24:
        scale = 24;
        break;
    case MF_MONO_FONT_18_A:
    case MF_MONO_FONT_18_B:
        scale = 18;
        break;
    default:
        return 0;
    }

    return strlen(str) * scale;
}
