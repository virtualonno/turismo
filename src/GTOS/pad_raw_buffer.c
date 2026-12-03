#include "gtos_internal.h"

unsigned char *pad_raw_buffer(unsigned int controller_idx)
{
    unsigned char *p = g_gtos_pad_latched_bufs[controller_idx >> 2];

    if ((p[1] & 0xf0) == 0x80) {
        p += ((controller_idx & 3) << 3) + 2;
    }
    return p;
}
