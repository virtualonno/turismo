#include "graphics/gt_render.h"

/* Matrix library: transposes a 3x3 matrix into dst; dst may be src. */

#include "math/matrix_transpose.inc"

/* Matrix library: dst = lhs * rhs on the GTE, one rhs column per MVMVA; dst may be rhs. */

#include "math/matrix_mul.inc"
