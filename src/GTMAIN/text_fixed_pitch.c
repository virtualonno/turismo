#include "gtmain_internal.h"

/* Text width with extra spacing: the font's width of the string plus spacing - 1 pixels per character. */
int font_string_width(int font, char *s);

int font_text_width_spaced(int face, char *text, int spacing)
{
    int len;
    char *p;

    len = 0;
    if (*text != 0) {
        p = text;
        do {
            ++p;
            ++len;
        } while (*p != 0);
    }
    return font_string_width(face, text) + len * (spacing - 1);
}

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
