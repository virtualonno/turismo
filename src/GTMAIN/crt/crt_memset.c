/* Word-aligned memset using unaligned head/tail stores (Polyphony mini-CRT). */
#include "hw/psx_intrinsics.h"
#include "gt_crt.h"

void *crt_memset(void *buf, int c, unsigned int n)
{
    unsigned char *dst = (unsigned char *)buf;
    unsigned char ch = c;

    if (n != 0) {
        if (n < 4) {
            unsigned char *p = dst;

            while (n-- != 0) {
                *p++ = ch;
            }
        } else {
            unsigned int v = ch;
            unsigned int word;
            unsigned int count;
            unsigned char *p;

            v |= v << 8;
            count = (unsigned int)dst & 3;
            word = v | (v << 16);
            if (count != 0) {
                PSX_SWR(word, dst, 0);
                count = 4 - count;
                dst += count;
                n -= count;
            }
            count = n >> 2;
            p = dst;
            while (count-- != 0) {
                *(unsigned int *)p = word;
                p += 4;
            }
            count = n & 3;
            if (count != 0) {
                p += count;
                PSX_SWL(word, p, -1);
            }
        }
    }
    return dst;
}
