#include "../gtos_internal.h"

/* Step past count length-prefixed strings. */

char *pstr_skip(char *p, int count)
{
    while (count != 0) {
        count--;
        p += *(unsigned char *)p + 1;
    }
    return p;
}

/* Step past count length-prefixed lists of halfwords. */

char *phalf_list_skip(char *p, int count)
{
    while (count != 0) {
        count--;
        p += *(unsigned char *)p * 2 + 1;
    }
    return p;
}
