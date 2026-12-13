#include "gt_render.h"

/* Matrix library: transposes a 3x3 matrix into dst; dst may be src. */

#include "matrix_transpose.inc"

/* Matrix library: dst = lhs * rhs on the GTE, one rhs column per MVMVA; dst may be rhs. */

#include "matrix_mul.inc"
