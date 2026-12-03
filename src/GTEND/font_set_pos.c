#include <stdarg.h>
#include <stddef.h>
#include "gtend_internal.h"
/* Moves the text origin to (x, y) and the mono cursor back to it. */

extern short g_gtend_font_origin_xy[];

void font_set_pos(int x, int y)
{
    g_gtend_font_origin_xy[0] = x;
    g_gtend_font_origin_xy[1] = y;
    g_gtend_font_cursor_metrics[0] = 0;
}

static void font_set_mono_width(int width)
{
    g_gtend_font_cursor_metrics[1] = width;
}

/* Starts the font's text in an ordering table: emits the font's texture page
   there, and the glyphs drawn next are linked after it. */

extern void *g_gtend_font_ot;

void font_begin_ot(void *ot)
{
    g_gtend_font_ot = font_emit_tpage(g_gtend_font, ot);
}

void fmt_vformat();

void font_printf_mono(int ot, int x, int y, char *fmt, ...)
{
    va_list ap;

    font_begin_ot(ot);
    font_set_pos(x, y);
    va_start(ap, fmt);
    fmt_vformat(font_putc_mono, fmt, ap);
    va_end(ap);
}
