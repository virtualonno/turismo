#include <stddef.h>
#include <stdarg.h>

int font_draw_char(unsigned char ch);
void font_set_pos(int x, int y);
int font_set_ot(int ot);
int fmt_vformat(int (*putc_fn)(int), char *fmt, char *ap);

void font_printf(int ot, int x, int y, char *fmt, ...)
{
    va_list ap;

    font_set_ot(ot);
    font_set_pos(x, y);
    va_start(ap, fmt);
    fmt_vformat(font_draw_char, fmt, ap);
    va_end(ap);
}
