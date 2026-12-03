/* Step past count length-prefixed strings. */
#include "gtos_internal.h"

char *pstr_skip(char *p, int count)
{
    while (count != 0) {
        count--;
        p += *(unsigned char *)p + 1;
    }
    return p;
}
