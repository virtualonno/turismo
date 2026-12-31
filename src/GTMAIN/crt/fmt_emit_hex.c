#include "../gtmain_internal.h"

int fmt_emit_hex(int (*putc_fn)(int), int flags, int width, int prec, unsigned long long val, int spec)
{
    char buf[32];
    const char *hex;
    int len;
    int shift;
    int started;

    len = 0;
    hex = (spec == 'x') ? "0123456789abcdef" : "0123456789ABCDEF";
    started = 0;
    for (shift = 60; shift >= 0; shift -= 4) {
        int d = (int)(val >> shift) & 15;
        if (started || d != 0) {
            started = 1;
            buf[len++] = hex[d];
        }
    }
    return fmt_emit_number(putc_fn, flags, width, prec, 0, buf, len, (spec == 'X') ? 17 : 16);
}

int fmt_parse_uint(char **pp)
{
    char *p = *pp;
    int val = 0;
    int c;

    while ((unsigned int)((c = *(unsigned char *)p) - '0') < 10) {
        p++;
        val = val * 10 + ((char)c - '0');
    }
    *pp = p;
    return val;
}

enum {
    FMT_LEN_DEFAULT = 0,
    FMT_LEN_SHORT = 1,
    FMT_LEN_LONG = 2,
    FMT_LEN_LONGLONG = 3
};

/* Lightweight printf-style formatter walking a 4-byte-aligned varargs stream for integer, string, and comma-grouped ('%t') specs. */
int fmt_vformat(int (*putc_fn)(int), char *fmt, char *ap)
{
    int count;
    char c;
    char *save_fmt;
    int flags;
    int width;
    int prec;
    int len_mod;

    count = 0;
    while ((c = *fmt++) != 0) {
        int dbl_pct = (c == '%');
        if (*fmt == '%') {
            dbl_pct &= 1;
        } else {
            dbl_pct = 0;
        }
        if (c != '%' || dbl_pct) {
            fmt += dbl_pct;
            if (putc_fn(c) != 0) {
                return -1;
            }
            count++;
            continue;
        }
        flags = 0;
        save_fmt = fmt;
        for (;; fmt++) {
            c = *fmt;
            switch ((char)c) {
            case '-': flags |= 1; continue;
            case '+': flags |= 2; continue;
            case '0': flags |= 4; continue;
            case ' ': flags |= 8; continue;
            case '#': flags |= 16; continue;
            }
            break;
        }
        width = -1;
        if (c >= '0' && c <= '9') {
            width = fmt_parse_uint(&fmt);
            c = *fmt;
        } else if (c == '*') {
            width = *(int *)ap;
            ap += 4;
            fmt++;
            c = *fmt;
        }
        prec = -1;
        if (c == '.') {
            fmt++;
            c = *fmt;
            if (c >= '0' && c <= '9') {
                prec = fmt_parse_uint(&fmt);
            } else if (c == '*') {
                width = *(int *)ap;
                ap += 4;
                fmt++;
            }
        }
        switch (*fmt++) {
        case 'h': len_mod = FMT_LEN_SHORT; break;
        case 'l': len_mod = FMT_LEN_LONG; break;
        case 'L': len_mod = FMT_LEN_LONGLONG; break;
        default: fmt--; len_mod = FMT_LEN_DEFAULT; break;
        }
        c = *fmt++;
        switch (c) {
        case 'd':
        case 'i':
        case 'o':
        case 't':
        case 'u':
        case 'x':
        case 'X':
        {
            long long sval;
            unsigned long long uval;
            int sign;
            int n;

            switch (len_mod) {
            case FMT_LEN_SHORT:
                sval = *(short *)ap;
                ap += 4;
                uval = sval & 0xffffULL;
                break;
            case FMT_LEN_LONGLONG:
                sval = *(long long *)ap;
                ap += 8;
                uval = sval;
                break;
            default:
                sval = *(int *)ap;
                ap += 4;
                uval = sval & 0xffffffffULL;
                break;
            }
            sign = 0;
            if (sval < 0 && (c == 'd' || c == 'i' || c == 't')) {
                uval = -sval;
                sign = '-';
            }
            switch (c) {
            case 'd':
            case 'u':
                n = fmt_emit_decimal(putc_fn, flags, width, prec, uval, sign, 0);
                break;
            case 't':
                n = fmt_emit_decimal(putc_fn, flags, width, prec, uval, sign, 1);
                break;
            case 'i':
            case 'o':
                n = fmt_emit_octal(putc_fn, flags, width, prec, uval, sign);
                break;
            case 'x':
            case 'X':
                n = fmt_emit_hex(putc_fn, flags, width, prec, uval, c);
                break;
            default:
                n = 0;
                break;
            }
            if (n < 0) {
                return -1;
            }
            count += n;
            break;
        }
        case 'e':
        case 'E':
        case 'f':
        case 'g':
        case 'G':
            if (len_mod < 2) {
                ap += 4;
            } else {
                ap += 8;
            }
            break;
        case 'n':
        case 'p':
            ap += 4;
            break;
        case 'c':
            if (putc_fn(*(char *)ap) < 0) {
                return -1;
            }
            ap += 4;
            count++;
            break;
        case 's':
        {
            int n = fmt_emit_string(putc_fn, flags, width, prec, *(char **)ap);
            if (n < 0) {
                return -1;
            }
            ap += 4;
            count += n;
            break;
        }
        default:
            fmt = save_fmt;
            break;
        }
    }
    return count;
}
