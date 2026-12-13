static unsigned char k_gtmain_bin_to_bcd_table[100] = {
#include "bin_to_bcd.inc"
};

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
