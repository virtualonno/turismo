#include <stdarg.h>
#include <stddef.h>
#include "font_glyph.h"

extern BitmapFontState g_gtos_font_state;
extern int g_gtos_font_ot_tail;
void *add_tpage(unsigned short *font, void *ot);
void font_set_pos(int, int);
int font_mono_putc(int ch);

void font_set_ot(int ot)
{
    g_gtos_font_ot_tail = (int)add_tpage((unsigned short *)&g_gtos_font_state, (void *)ot);
}
int fmt_vformat(int (*putc_fn)(int), char *fmt, char *ap);

static void font_mono_printf(int ot, int x, int y, char *fmt, ...)
{
    va_list ap;

    font_set_ot(ot);
    font_set_pos(x, y);
    va_start(ap, fmt);
    fmt_vformat((int (*)(int))font_mono_putc, fmt, (char *)ap);
    va_end(ap);
}

static void font_mono_puts(int ot, int x, int y, char *s)
{
    int c;

    font_set_ot(ot);
    font_set_pos(x, y);
    while ((c = *s) != 0) {
        s++;
        font_mono_putc(c);
    }
}
