#include <inline_c.h>
#include "../gtmain_internal.h"
#include "hw/gte_inline.h"

int atan2_long(int x, int y)
{
    int s;

    s = y ^ (y >> 31);
    s |= x ^ (x >> 31);

    gte_ldlzc(s);
    gte_nop();
    gte_nop();
    GTE_GET_LZCR(s);
    s = 18 - s;
    if (s > 0) {
        y >>= s;
        x >>= s;
    }
    return (short)fixed_atan2((short)x, (short)y);
}
