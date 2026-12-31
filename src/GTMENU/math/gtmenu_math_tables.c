/* Fixed-point sqrt(1-x^2), atan2 octant, binary-to-BCD, asin, and atan lookup tables (24,712 B). */

#include "math/trig_cos_from_sin_q12.inc"

#include "math/trig_atan2_octants.inc"

#define BIN_TO_BCD_TABLE k_boot_bin_to_bcd_table
#include "math/bin_to_bcd.inc"
#undef BIN_TO_BCD_TABLE

#include "math/trig_asin_q12.inc"

#include "math/trig_atan_q12.inc"
