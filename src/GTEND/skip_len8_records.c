/* Steps past count records, each a length byte and that many bytes. */
#include "gtend_internal.h"

char *skip_len8_records(char *p, int count)
{
    while (count != 0) {
        count--;
        p += *(unsigned char *)p + 1;
    }
    return p;
}

char *skip_len8_u16_records(char *p, int count)
{
    if (count != 0) {
        do {
            unsigned char len = *p;
            count--;
            p += (len << 1) + 1;
        } while (count != 0);
    }
    return p;
}
