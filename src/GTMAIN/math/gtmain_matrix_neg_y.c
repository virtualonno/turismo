#include "math/matrix_helpers.h"

void matrix_neg_y(unsigned int *dst, unsigned int *src)
{
    gt_matrix_neg_y_inline(dst, src);
}
