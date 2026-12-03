/* matrix_shift_left(dst, src, shift): negates shift and falls through into matrix_shift_right. */
	.text
	.set	noreorder
	.set	noat
	.globl	matrix_shift_left
	.ent	matrix_shift_left
matrix_shift_left:
	sub	$6, $0, $6
	.end	matrix_shift_left
