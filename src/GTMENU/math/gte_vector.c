#include <sys/types.h>
#include <libgte.h>
#include <inline_c.h>
#include "../gtmenu_internal.h"

#include "math/matrix_mul_svec.inc"

#include "math/matrix_helpers.h"

void matrix_negate_y_row(unsigned int *dst, unsigned int *src)
{
    gt_matrix_neg_y_inline(dst, src);
}
