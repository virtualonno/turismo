#include "gt_crt.h"
#include "../gtmain_internal.h"

int fmt_buf_putc(int ch)
{
    int dst;

    dst = g_gtmain_sprintf_cursor;
    g_gtmain_sprintf_cursor = dst + 1;
    *(char *)dst = ch;
    return 0;
}

int crt_vsprintf(char *buf, const char *fmt, char *ap)
{
    int n;

    g_gtmain_sprintf_cursor = buf;
    n = fmt_vformat(fmt_buf_putc, fmt, ap);
    buf[n] = 0;
    return n;
}
