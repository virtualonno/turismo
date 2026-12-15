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

int font_string_width(int font, char *s);
void font_print_string(void *ot, int x, int y, const char *str);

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
        w = font_string_width(font_id, buf);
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
        font_print_string(ot, x, y, (int)buf);
    }
}
