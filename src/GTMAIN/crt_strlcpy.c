/* Copies src, its terminator included, into dst, copying at most size bytes. */
#include "gt_crt.h"

void crt_strlcpy(int dst, int src, int size)
{
    int from;
    int len;

    from = src;
    len = crt_strlen(from) + 1;
    if ((unsigned char)((unsigned int)size < len) != 0) {
        len = size;
    }
    crt_memcpy(dst, from, len);
}
