/* Fixed-point Q12 sin/cos lookup tables (gt_sin_tbl, gt_cos_tbl; 10,240 B). */

short gt_sin_tbl[1024] = {
#include "trig_sin_quarter_q12.inc"
};

short gt_cos_tbl[4096] = {
#include "trig_cos_q12.inc"
};
