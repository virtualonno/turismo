#define BIN_TO_BCD_STATIC
#define BIN_TO_BCD_TABLE k_gtmain_bin_to_bcd_table
#include "math/bin_to_bcd.inc"
#undef BIN_TO_BCD_TABLE
#undef BIN_TO_BCD_STATIC

unsigned int uint_to_bcd(unsigned int number)
{
    int shift = 0;
    unsigned int res = 0;

    while (number != 0 && shift < 32) {
        int r = number % 100;
        number /= 100;
        r = k_gtmain_bin_to_bcd_table[r] << shift;
        res |= r;
        shift += 8;
    }
    return res;
}
