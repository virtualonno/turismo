/* Fixed-point sqrt(1-x^2), atan2 octant, asin, and atan lookup tables. */

short k_cos_from_sin_q12_table[4098] = {
#include "trig_cos_from_sin_q12.inc"
};

#include "trig_atan2_octants.inc"

short k_asin_q12_table[4098] = {
#include "trig_asin_q12.inc"
};

short k_atan_q12_table[4098] = {
#include "trig_atan_q12.inc"
};
