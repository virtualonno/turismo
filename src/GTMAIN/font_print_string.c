/* Draws a string in the bitmap font. */
#include "gtmain_internal.h"

void font_render_string(BitmapFontState *fs, void *ot, int x, int y, char *s);

int font_print_string(int ot, int x, int y, int text)
{
    font_render_string(&g_gtmain_font_state, (void *)ot, x, y, (char *)text);
}

