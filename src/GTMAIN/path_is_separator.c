#include "gtmain_internal.h"

int path_is_separator(int ch)
{
    int c;
    int v2;

    c = ch << 0x18 >> 0x18;
    if (c == 0x2f || c == 0x5c) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}
