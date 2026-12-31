#include "math/matrix_helpers.h"

/* Copies a packed MATRIX with its second row (m10, m11, m12) negated; dst may be src. */
#include "../gtos_internal.h"

void matrix_neg_y(unsigned int *dst, unsigned int *src)
{
    gt_matrix_neg_y_inline(dst, src);
}
