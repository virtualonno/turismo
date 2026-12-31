/* Draws a string in the bitmap font. */
#include "font/font_glyph.h"

void font_render_string(BitmapFontState *fs, unsigned int *ot, int x, int y, char *s);

void font_print_string(unsigned int *ot, int x, int y, const char *text)
{
    font_render_string(&g_gtmain_font_state, ot, x, y, (char *)text);
}
