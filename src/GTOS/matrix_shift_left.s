/* matrix_shift_left(dst, src, shift): negates shift and falls through into matrix_shift_right.
 * Both pointers pass through unchanged; this contract covers only the fall-through stub.
 * In: a0, a1, a2
 * Clobbers: a2
 */
	.text
	.set	noreorder
	.set	noat
	.globl	matrix_shift_left
	.ent	matrix_shift_left
matrix_shift_left:
	sub	$6, $0, $6
	.end	matrix_shift_left
