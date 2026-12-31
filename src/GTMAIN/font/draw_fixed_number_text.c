#include "../gtmain_internal.h"
#include "../race_font.h"

void draw_fixed_number_text(unsigned int *ot, int cur_x, int y, unsigned char *str, int face)
{
    char buf[2];
    int dw, cw, mw;
    unsigned char c;

    buf[1] = 0;
    switch (face) {
    case RACE_FONT_8:
        dw = 7;
        cw = 3;
        mw = 7;
        break;
    case RACE_FONT_12:
        dw = 8;
        cw = 4;
        mw = 8;
        break;
    case RACE_FONT_24:
    default:
        dw = 13;
        cw = 5;
        mw = 9;
        break;
    }
    while ((c = *str++) != 0) {
        int w;
        int x;
        buf[0] = c;
        w = font_string_width(face, buf);
        if ((unsigned int)(c - '0') < 10) {
            cur_x += dw;
            x = cur_x - ((dw + w) >> 1);
        } else if ((signed char)c == '-') {
            cur_x += mw;
            x = cur_x - ((dw + w) >> 1);
        } else {
            x = cur_x;
            cur_x += cw;
        }
        font_print_string(ot, x, y, buf);
    }
}
