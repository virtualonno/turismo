#include "gtmenu_internal.h"

extern unsigned int k_gtmenu_huff_decode_table[];
/* Each leading-zero count selects a row of 64 decode words, starting at count 1. */
#define VLC_ROW_BYTES (64 * sizeof(unsigned int))

void mdec_vlc_decode(unsigned short *in_hdr, unsigned short *out)
{
    unsigned short *out_p;
    unsigned short *in;
    int left;
    unsigned int bits;
    unsigned int q;
    unsigned short *end;
    int code;
    unsigned int e;
    int v;
    int n;
    int t;

    out_p = out + 2;
    in = in_hdr + 6;
    left = 16;
    out[0] = in_hdr[0];
    out[1] = in_hdr[1];
    bits = in_hdr[4];
    q = in_hdr[2] << 10;
    end = out_p + in_hdr[0] * 2;
    bits <<= 16;
    bits |= in_hdr[5];
    for (;;) {
        unsigned int dc = bits >> 22;
        if (dc == 511)
            break;
        *out_p++ = q | dc;
        n = 10;
        for (;;) {
            left -= n;
            bits <<= n;
            if (left <= 0) {
                left += 16;
                bits |= *in++ << (16 - left);
            }
            __asm__ volatile ("mtc2 %0, $30" : : "r"(bits));
            if ((int)bits < 0) {
                code = bits >> 29;
                if (code < 6) {
                    n = 2;
                    break;
                }
                n = 3;
                v = 1023;
                if (code == 6)
                    v = 1;
                *out_p++ = v;
            } else {
                __asm__ volatile ("mfc2 %0, $31" : "=r"(n));
                t = n << 8;
                if ((bits >> 23) == 0) {
                    left -= 9;
                    bits <<= 9;
                    if (left <= 0) {
                        left += 16;
                        bits |= *in++ << (16 - left);
                    }
                    n -= 9;
                } else if (n == 5) {
                    left -= 6;
                    bits <<= 6;
                    if (left <= 0) {
                        left += 16;
                        bits |= *in++ << (16 - left);
                    }
                    *out_p++ = bits >> 16;
                    n = 16;
                    continue;
                }
                t += (bits >> (23 - n)) & 0xfc;
                e = *(unsigned int *)((char *)k_gtmenu_huff_decode_table + (t - VLC_ROW_BYTES));
                out_p++;
                n = e >> 26;
                out_p[-1] = e;
            }
        }
        *out_p++ = 0xfe00;
        left -= n;
        bits <<= n;
        if (left <= 0) {
            left += 16;
            bits |= *in++ << (16 - left);
        }
    }
    while (out_p < end)
        *out_p++ = 0xfe00;
}
