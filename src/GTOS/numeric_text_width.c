#include "gtos_internal.h"

enum {
    GTOS_NUM_WIDTH_FONT_SMALL = 1,
    GTOS_NUM_WIDTH_FONT_MEDIUM = 2,
    GTOS_NUM_WIDTH_FONT_LARGE = 3
};

int numeric_text_width(int font_id, char *str)
{
    int w = 0;
    int d_w, dash_w, other_w;
    unsigned char c;

    switch (font_id) {
    case GTOS_NUM_WIDTH_FONT_SMALL:
        d_w = 7; other_w = 3; dash_w = 7;
        break;
    case GTOS_NUM_WIDTH_FONT_MEDIUM:
        d_w = 8; other_w = 4; dash_w = 8;
        break;
    case GTOS_NUM_WIDTH_FONT_LARGE:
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
