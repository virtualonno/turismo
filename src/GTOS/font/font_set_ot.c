#include <stdarg.h>
#include <stddef.h>
#include "font/font_glyph.h"
#include "system/system_decls.h"
#include "../gtos_data_externs.h"

unsigned int *add_tpage(unsigned short *font, unsigned int *ot);
int font_mono_putc(int ch);

void font_set_ot(int ot)
{
    g_gtos_font_ot_tail = (int)add_tpage((unsigned short *)&g_gtos_font_state, (unsigned int *)ot);
}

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
