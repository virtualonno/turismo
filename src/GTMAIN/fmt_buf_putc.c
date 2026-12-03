#include "gtmain_internal.h"

int fmt_buf_putc(int ch)
{
    int dst;

    dst = g_gtmain_sprintf_cursor;
    g_gtmain_sprintf_cursor = dst + 1;
    *(char *)dst = ch;
    return 0;
}
