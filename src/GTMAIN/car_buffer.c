#include "gt_crt.h"
#include "input_stream.h"
#include "gtmain_internal.h"

void reset_car_buffer(struct InputStream *buf, int keep)
{
    int value;

    if (buf != 0) {
        if (keep == 0) {
            crt_memset(buf, 0, 0x2018);
            value = -1;
        } else {
            crt_memset(&buf->flags, 0, 5);
            value = buf->length;
            buf->ended = 0;
            buf->offset = 0;
            buf->remaining = value;
            value = -1;
        }
        buf->repeat = value;
    }
}
