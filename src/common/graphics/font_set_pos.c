/* Bitmap font: sets where mono text starts and returns its cursor there. */
#include "font/font_glyph.h"

void font_set_pos(int x, int y)
{
    g_font_origin_x = x;
    g_font_origin_y = y;
    g_font_cursor_x = 0;
}
