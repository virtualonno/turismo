#include "gtmain_internal.h"
#include "race_font.h"

int fixed_number_text_width(int face, char *str)
{
    int w = 0;
    int d_w, dash_w, other_w;
    unsigned char c;

    switch (face) {
    case RACE_FONT_8:
        d_w = 7; other_w = 3; dash_w = 7;
        break;
    case RACE_FONT_12:
        d_w = 8; other_w = 4; dash_w = 8;
        break;
    case RACE_FONT_24:
    default:
        d_w = 13; other_w = 5; dash_w = 9;
        break;
    }
    while ((c = *str++) != 0) {
        if ((unsigned char)(c - '0') < 10) {
            w += d_w;
        } else if ((signed char)c == '-') {
            w += dash_w;
        } else {
            w += other_w;
        }
    }
    return w;
}
