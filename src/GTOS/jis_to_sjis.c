#include "gtos_internal.h"

unsigned short jis_to_sjis_gtos(unsigned short jis)
{
    unsigned int hi, lo, r;
    if (jis == 11647) {
        return 0x877f;
    }
    hi = jis >> 8;
    lo = jis & 0xff;
    r = ((hi + 33) << 7) ^ 0xa000;
    if ((hi & 1) == 0) {
        r -= 2;
    } else {
        r -= (lo < 96);
        r += 32;
    }
    return r + lo;
}
