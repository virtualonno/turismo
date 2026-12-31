/* Credits font: draw string s at x, y into ordering table ot. */
#include "../gtend_internal.h"

void font_draw_string(unsigned int *ot, int x, int y, char *s)
{
    font_render_string(&g_gtend_font, ot, x, y, s);
}
