#include <sys/types.h>
#include <libgte.h>
#include <inline_c.h>
#include "../gtmain_internal.h"

/* Shifts each element of a 3x3 matrix right by shift, or left when shift is negative.
   Entered directly or by fallthrough from gtmain_matrix_shift_left (gtmain_matrix_shift_left.s). */

#include "math/matrix_shift_right.inc"

#include "math/matrix_transpose.inc"

#include "math/matrix_mul_svec.inc"
