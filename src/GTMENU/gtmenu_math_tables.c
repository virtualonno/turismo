/* Fixed-point sqrt(1-x^2), atan2 octant, binary-to-BCD, asin, and atan lookup tables (24,712 B). */

short k_cos_from_sin_q12_table[4098] = {
#include "trig_cos_from_sin_q12.inc"
};

#include "trig_atan2_octants.inc"

unsigned char k_boot_bin_to_bcd_table[100] = {
#include "bin_to_bcd.inc"
};

short k_asin_q12_table[4098] = {
#include "trig_asin_q12.inc"
};

short k_atan_q12_table[4098] = {
#include "trig_atan_q12.inc"
};
