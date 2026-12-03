/* Trusted-asset LZ77 decoder for GTZIP payloads: expands up to `rem` output
 * bytes into `dst_base` and returns `dst_base`.
 *
 * Contract: `rem` bounds output bytes only -- there is no source-length check.
 * Callers must pass a valid stream with sufficient readable source bytes for
 * the unaligned 32-bit reads and backreferences solely within already written
 * output. */
#include "psx_hw.h"

void *gtzip_decompress(unsigned char *dst_base, unsigned char *src, int rem)
{
    unsigned char *dst = dst_base;
    int flags = 0;
    int bit = 0;                /* current flag-bit index (0..7) */

    while (rem > 0) {
        unsigned int w;

        if (bit == 0) {
            flags = *src++;
        } else {
            flags >>= 1;
        }
        /* First-half unaligned load: literal tokens consume only the low byte;
         * match tokens complete the 32-bit word with PSX_LWL after advancing src. */
        PSX_LWR(w, src, 0);
        src++;
        if (!(flags & 1)) {
            *dst++ = w;
            rem--;
        } else {
            int len;
            int dist;
            int hi;             /* nonzero selects 15-bit long-distance encoding */

            PSX_LWL(w, src, 2);
            src++;
            len = w & 0xff;
            dist = w >> 8;
            hi = dist & 0x80;
            dist &= 0x7f;
            if (hi != 0) {
                dist = (dist << 8) | ((w >> 16) & 0xff);
                src++;
            }
            len += 3;
            rem -= len;
            dist++;
            if (rem < 0) {
                len += rem;
            }
            {
                unsigned char *copy = dst - dist;

                /* A 4-byte load/store snapshot is valid only when dist >= 4;
                 * shorter distances overlap within 4 bytes and need the byte loop. */
                if (dist >= 4) {
                    while (len >= 4) {
                        PSX_LWR(w, copy, 0);
                        PSX_LWL(w, copy, 3);
                        len -= 4;
                        PSX_STORE_UNALIGNED32(w, dst);
                        copy += 4;
                        dst += 4;
                    }
                }
                while (len != 0) {
                    len--;
                    *dst++ = *copy++;
                }
            }
        }
        bit = (bit + 1) & 7;
    }
    return dst_base;
}
