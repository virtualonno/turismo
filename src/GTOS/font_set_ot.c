#include <stdarg.h>
#include <stddef.h>
#include "gtos_internal.h"

extern int g_gtos_font_ot_tail;

void font_set_ot(int ot)
{
    g_gtos_font_ot_tail = add_tpage((int)g_gtos_font_state, ot);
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
