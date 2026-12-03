/* gtmain_matrix_shift_left(dst, src, shift): negates shift and falls through into gtmain_matrix_shift_right. */
	.text
	.set	noreorder
	.set	noat
	.globl	gtmain_matrix_shift_left
	.ent	gtmain_matrix_shift_left
gtmain_matrix_shift_left:
	sub	$6, $0, $6
	.end	gtmain_matrix_shift_left
