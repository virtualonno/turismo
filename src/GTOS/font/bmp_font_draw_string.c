/* String drawing in the shell's bitmap font. */
#include "font/font_glyph.h"
#include "../gtos_internal.h"
#include "font/font_decls.h"


void font_print_string(unsigned int *ot, int x, int y, const char *str)
{
    font_state_draw_string(&g_gtos_font_state, ot, x, y, (char *)str);
}
