/* Copies a packed MATRIX with its second row (m10, m11, m12) negated; dst may be src. */
#include "gtos_internal.h"

void matrix_neg_y(unsigned int *dst, unsigned int *src)
{
#include "matrix_neg_y.inc"
}
