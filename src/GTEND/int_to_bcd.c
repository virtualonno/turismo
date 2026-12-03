#include "gtend_internal.h"

extern unsigned char k_gtend_bin_to_bcd_table[];

unsigned int int_to_bcd(unsigned int number)
{
    int shift = 0;
    unsigned int res = 0;

    while (number != 0 && shift < 32) {
        int r = number % 100;
        number /= 100;
        r = k_gtend_bin_to_bcd_table[r] << shift;
        res |= r;
        shift += 8;
    }
    return res;
}
