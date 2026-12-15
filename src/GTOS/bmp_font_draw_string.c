/* String drawing in the shell's bitmap font. */
#include "font_glyph.h"
#include "gtos_internal.h"

void font_state_draw_string(BitmapFontState *fs, void *ot, int x, int y, char *s);

void font_print_string(void *ot, int x, int y, const char *str)
{
    font_state_draw_string(&g_gtos_font_state, ot, x, y, (char *)str);
}
