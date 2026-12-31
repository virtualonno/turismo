/* Fixed-point Q12 sin/cos lookup tables (gt_sin_tbl, gt_cos_tbl; 10,240 B). */

#include "math/trig_sin_quarter_q12.inc"

#define TRIG_COS_Q12_TABLE gt_cos_tbl
#include "math/trig_cos_q12.inc"
#undef TRIG_COS_Q12_TABLE
