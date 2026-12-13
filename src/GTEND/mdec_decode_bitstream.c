/* Decodes a compressed MDEC macroblock bitstream into run-level tokens using GTE LZCS/LZCR. */
#include "gtend_internal.h"

extern unsigned int k_gtend_mdec_vlc_table[];
/* Each leading-zero count selects a row of 64 decode words, starting at count 1. */
#define VLC_ROW_BYTES (64 * sizeof(unsigned int))
void *gtzip_decompress(void *, void *, int);

void mdec_decode_bitstream(unsigned short *in_hdr, unsigned short *out)
{
    unsigned short *src;
    unsigned short *dc_src;
    unsigned short *dst;
    unsigned short *end;
    unsigned char *dc_hi;
    unsigned char *dc_lo;
    unsigned char *dc_buf;
    unsigned int buf;
    unsigned int w1;
    unsigned int val;
    int blocks;
    int bits;
    int n;
    int tbl_off;

    out[0] = in_hdr[0];
    out[1] = in_hdr[1];
    blocks = (((int)in_hdr[2] + 15) >> 4) * (((int)in_hdr[3] + 15) >> 4) * 6;
    src = in_hdr + 5;
    dc_src = src;
    src = (unsigned short *)((unsigned char *)src + in_hdr[4]);
    dc_buf = (unsigned char *)gtzip_decompress(__builtin_alloca(blocks * 2), dc_src, blocks * 2);
    buf = src[0];
    w1 = src[1];
    src += 2;
    bits = 16;
    dc_hi = dc_buf;
    dc_lo = dc_hi + blocks;
    dst = out + 2;
    buf <<= 16;
    buf |= w1;

    while (blocks-- != 0) {
        *dst++ = (*dc_hi++ << 8) | *dc_lo++;
        for (;; (bits -= n, buf <<= n, bits <= 0 ? (bits += 16, buf |= (unsigned int)(*src++) << (16 - bits)) : 0)) {
            __asm__ volatile ("mtc2 %0, $30" : : "r"(buf));
            if ((int)buf < 0) {
                int top = buf >> 29;
                int v;
                if (top < 6) {
                    *dst++ = 0xfe00;
                    bits -= 2;
                    buf <<= 2;
                    if (bits <= 0) {
                        bits += 16;
                        buf |= (unsigned int)(*src++) << (16 - bits);
                    }
                    break;
                }
                n = 3;
                v = 1023;
                if (top == 6) {
                    v = 1;
                }
                *dst++ = v;
            } else {
                int lz;
                __asm__ volatile ("mfc2 %0, $31" : "=r"(lz));
                tbl_off = lz << 8;
                if ((buf >> 23) == 0) {
                    bits -= 9;
                    buf <<= 9;
                    if (bits <= 0) {
                        bits += 16;
                        buf |= (unsigned int)(*src++) << (16 - bits);
                    }
                    lz -= 9;
                } else if (lz == 5) {
                    bits -= 6;
                    buf <<= 6;
                    if (bits <= 0) {
                        bits += 16;
                        buf |= (unsigned int)(*src++) << (16 - bits);
                    }
                    *dst++ = buf >> 16;
                    n = 16;
                    continue;
                }
                tbl_off += (buf >> (23 - lz)) & 0xfc;
                val = *(unsigned int *)((char *)k_gtend_mdec_vlc_table + (tbl_off - VLC_ROW_BYTES));
                dst++;
                n = val >> 26;
                dst[-1] = val;
            }
        }
    }

    end = out + 2 + (out[0] << 1);
    while (dst < end) {
        *dst++ = 0xfe00;
    }
}
