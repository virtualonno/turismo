#include <inline_c.h>
#include "gtmain_internal.h"


int atan2_long(int x, int y)
{
    int s;

    s = y ^ (y >> 31);
    s |= x ^ (x >> 31);

    gte_ldlzc(s);
    gte_nop();
    gte_nop();
    __asm__ volatile ("mfc2 %0, $31" : "=r"(s));
    s = 18 - s;
    if (s > 0) {
        y >>= s;
        x >>= s;
    }
    return (short)atan2_short((short)x, (short)y);
}
