/* Identity rotation matrix, fixed-point sin/cos lookup tables, and grayscale CLUT (10,260 B). */

#include "math/math_decls.h"
short k_gtmenu_identity_rot_mat[10] = {
    4096, 0, 0, 0, 4096, 0, 0, 0, 4096, 0,
};

#include "math/trig_sin_quarter_q12.inc"

#define TRIG_COS_Q12_TABLE k_gtmenu_rcos_table
#include "math/trig_cos_q12.inc"
#undef TRIG_COS_Q12_TABLE

unsigned short k_gtmenu_grayscale_clut16[16] = {
    0x0000, 0x0842, 0x14a5, 0x1ce7, 0x2529, 0x2d6b, 0x35ad, 0x3def,
    0x4631, 0x4e73, 0x56b5, 0x5ef7, 0x6739, 0x6f7b, 0x77bd, 0x7fff,
};
