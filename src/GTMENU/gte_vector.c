#include <sys/types.h>
#include <libgte.h>
#include <inline_c.h>
#include "gtmenu_internal.h"

#include "matrix_mul_svec.inc"

void matrix_negate_y_row(unsigned int *dst, unsigned int *src)
{
#include "matrix_neg_y.inc"
}
