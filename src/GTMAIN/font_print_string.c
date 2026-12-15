/* Draws a string in the bitmap font. */
#include "font_glyph.h"

void font_render_string(BitmapFontState *fs, void *ot, int x, int y, char *s);

void font_print_string(void *ot, int x, int y, const char *text)
{
    font_render_string(&g_gtmain_font_state, ot, x, y, (char *)text);
}
