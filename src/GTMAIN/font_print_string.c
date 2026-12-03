/* Draws a string in the bitmap font. */
#include "gtmain_internal.h"

void font_render_string(void *fs, void *ot, int x, int y, char *s);

int font_print_string(int ot, int x, int y, int text)
{
    font_render_string(g_gtmain_font_state, (void *)ot, x, y, (char *)text);
}
asm("\t.globl\tbmp_font_draw_string\nbmp_font_draw_string = font_print_string\n");
