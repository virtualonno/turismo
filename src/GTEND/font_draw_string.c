/* Credits font: draw string s at x, y into ordering table ot. */
#include "gtend_internal.h"
#include "font.h"

void font_render_string(FontState *fs, void *ot, int x, int y, char *s);

void font_draw_string(void *ot, int x, int y, char *s)
{
    font_render_string(g_gtend_font, ot, x, y, s);
}
