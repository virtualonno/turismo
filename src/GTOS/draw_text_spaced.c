/* Text drawing: each character centred in a cell of fixed pitch. */
#include "gtos_internal.h"

const char char_text[2] = " ";
int font_string_width(int font, char *s);
int font_print_string(int ot, int x, int y, int str);

void draw_text_spaced(int ot, int x, int y, char *text, int pitch, int font)
{
    char *buf = (char *)char_text;
    while (1) {
        char c = *text;
        int w;
        if (c == 0) {
            break;
        }
        *buf = c;
        text++;
        w = font_string_width(font, buf);
        font_print_string(ot, x + ((pitch - w) >> 1), y, (int)buf);
        x += pitch;
    }
}
