#include "gtos_internal.h"

int font_string_width_gtos(int font, char *s);
int bmp_font_draw_string(int ot, int x, int y, int str);

enum {
    GTOS_NUM_DRAW_FONT_SMALL = 1,
    GTOS_NUM_DRAW_FONT_MEDIUM = 2,
    GTOS_NUM_DRAW_FONT_LARGE = 3
};

void draw_numeric_text(int ot, int cur_x, int y, unsigned char *str, int font_id)
{
    int step, sp, dash;
    char buf[2];
    unsigned char c;

    buf[1] = 0;
    switch (font_id) {
    case GTOS_NUM_DRAW_FONT_SMALL:
        step = 7;
        sp = 3;
        dash = 7;
        break;
    case GTOS_NUM_DRAW_FONT_MEDIUM:
        step = 8;
        sp = 4;
        dash = 8;
        break;
    case GTOS_NUM_DRAW_FONT_LARGE:
    default:
        step = 13;
        sp = 5;
        dash = 9;
        break;
    }
    while ((c = *str++) != 0) {
        int w, x;
        buf[0] = c;
        w = font_string_width_gtos(font_id, buf);
        if (c >= '0' && c <= '9') {
            cur_x += step;
            x = cur_x - ((step + w) >> 1);
        } else if ((signed char)c == '-') {
            cur_x += dash;
            x = cur_x - ((step + w) >> 1);
        } else {
            x = cur_x;
            cur_x += sp;
        }
        bmp_font_draw_string(ot, x, y, (int)buf);
    }
}
