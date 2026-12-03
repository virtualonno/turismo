#include "gtmenu_internal.h"

extern unsigned char k_boot_bin_to_bcd_table[];

unsigned int uint_to_bcd(unsigned int decimal)
{
    int shift = 0;
    unsigned int res = 0;

    while (decimal != 0 && shift < 32) {
        int r = decimal % 100;
        decimal /= 100;
        r = k_boot_bin_to_bcd_table[r] << shift;
        res |= r;
        shift += 8;
    }
    return res;
}
