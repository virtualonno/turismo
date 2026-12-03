#include "gtmain_internal.h"

extern unsigned char g_gtmain_pad_snapshot_buf[];

unsigned char *pad_raw_buffer(unsigned int port)
{
    unsigned char *p = g_gtmain_pad_snapshot_buf + ((port >> 2) << 6);
    if ((p[1] & 0xf0) == 0x80) {
        p += ((port & 3) << 3) + 2;
    }
    return p;
}
