#include "gt_crt.h"
#include "gtmain_internal.h"

int fmt_emit_string(int (*putc_fn)(int), int flags, int width, int prec, const char *s)
{
    int len;
    int lpad;
    int rpad;
    char padc;
    int i;
    int count;

    rpad = 0;
    lpad = 0;
    count = 0;
    len = crt_strlen(s);
    if (prec >= 0 && prec < len) {
        len = prec;
    }
    width -= len;
    if (width < 0) {
        width = 0;
    }
    if (!(flags & 1)) {
        lpad = width;
    } else {
        rpad = width;
    }
    padc = (flags & 4) ? '0' : ' ';
    for (i = 0; i < lpad; i++) {
        if (putc_fn(padc) < 0) {
            return -1;
        }
        count++;
    }
    for (i = 0; i < len; i++) {
        if (putc_fn(s[i]) < 0) {
            return -1;
        }
        count++;
    }
    for (i = 0; i < rpad; i++) {
        if (putc_fn(' ') < 0) {
            return -1;
        }
        count++;
    }
    return count;
}

int fmt_emit_number(int (*putc_fn)(int), int flags, int width, int prec, char sign, const char *digits, int ndigits, int base)
{
    char prefix[8];
    int plen;
    int lpad;
    int zpad;
    int rpad;
    int i;
    int count;

    rpad = 0;
    plen = 0;
    lpad = 0;
    if (width < 0) {
        width = 0;
    }
    if (prec < 0) {
        prec = 1;
    }
    if (base <= 10) {
        if (sign != '-' && (flags & 2)) {
            sign = '+';
        }
        if (sign != 0) {
            prefix[plen++] = sign;
        }
    }
    if (flags & 16) {
        if (base >= 8) {
            prefix[plen++] = '0';
        }
        if (base >= 16) {
            prefix[plen++] = (base & 1) ? 'X' : 'x';
        }
    }
    zpad = prec - ndigits;
    if (zpad < 0) {
        zpad = 0;
    }
    if ((ndigits | zpad) == 0) {
        lpad = width;
        plen = 0;
    } else {
        {
            int t = width - (plen + ndigits);
            i = t - zpad;
        }
        if (i < 0) {
            zpad += i;
            if (zpad <= 0) {
                zpad = (ndigits == 0);
            }
        } else if (!(flags & 1)) {
            if (flags & 4) {
                zpad += i;
            } else {
                lpad = i;
            }
        } else {
            rpad = i;
        }
    }
    count = 0;
    for (i = 0; i < lpad; i++) {
        if (putc_fn(' ') < 0) {
            return -1;
        }
        count++;
    }
    for (i = 0; i < plen; i++) {
        if (putc_fn(prefix[i]) < 0) {
            return -1;
        }
        count++;
    }
    for (i = 0; i < zpad; i++) {
        if (putc_fn('0') < 0) {
            return -1;
        }
        count++;
    }
    for (i = 0; i < ndigits; i++) {
        if (putc_fn(digits[i]) < 0) {
            return -1;
        }
        count++;
    }
    for (i = 0; i < rpad; i++) {
        if (putc_fn(' ') < 0) {
            return -1;
        }
        count++;
    }
    return count;
}

extern unsigned long long k_gtmain_crt_pow10_u64_table[];

int fmt_emit_decimal(int (*putc_fn)(int), int flags, int width, int prec, unsigned long long val, int sign, int is_fixed)
{
    char buf[32];
    int started;
    int len;
    int i;

    if (is_fixed != 0 && prec >= 0) {
        is_fixed = 18 - prec;
        if (is_fixed < 0) {
            is_fixed = 19;
        }
    } else {
        is_fixed = 19;
    }
    started = 0;
    len = 0;
    for (i = 0; i < 19; i++) {
        unsigned long long p10 = k_gtmain_crt_pow10_u64_table[i];
        int d;
        char c;

        for (d = 0; val >= p10; d++, val -= p10) {
        }
        c = d + '0';
        if (started || d != 0 || i == is_fixed) {
            if (i == is_fixed) {
                buf[len++] = c;
                c = '.';
            }
            buf[len++] = c;
            started = 1;
        }
    }
    return fmt_emit_number(putc_fn, flags, width, prec, (char)sign, buf, len, 10);
}


int fmt_emit_octal(int (*putc_fn)(int), int flags, int width, int prec, unsigned long long val, int sign)
{
    char buf[32];
    int len = 1;
    int shift = 63;

    buf[0] = sign;
    sign = 0;
    for (; shift >= 0; shift -= 3) {
        int d = (int)(val >> shift) & 7;
        if (sign || d != 0) {
            sign = 1;
            buf[len++] = d + '0';
        }
    }
    return fmt_emit_number(putc_fn, flags, width, prec, buf[0], buf + 1, len - 1, 8);
}
