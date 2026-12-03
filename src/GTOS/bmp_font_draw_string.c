/* String drawing in the shell's bitmap font. */
#include "font_glyph.h"
#include "gtos_internal.h"

void font_state_draw_string(BitmapFontState *fs, void *ot, int x, int y, char *s);

int font_print_string(int ot, int x, int y, int str)
{
    font_state_draw_string(&g_gtos_font_state, (void *)ot, x, y, (char *)str);
}
