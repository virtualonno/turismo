#include "gtmain_internal.h"

extern const char glyph_text[];
void draw_text_fixed_pitch(int ot, int x, int y, char *str, int pitch, int font)
{
    char *buf = (char *)glyph_text;
    while (1) {
        char c = *str;
        int w;
        if (c == 0) {
            break;
        }
        *buf = c;
        str++;
        w = font_string_width(font, buf);
        font_print_string(ot, x + ((pitch - w) >> 1), y, (int)buf);
        x += pitch;
    }
}
