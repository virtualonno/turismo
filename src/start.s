/* Program entry (_start) and exit return (_crt_return) for the Polyphony mini-CRT.
   Saves caller $s0-$s7, $sp, and $ra, switches to g_crt_stack_top if nonzero, and
   jumps to _crt_start; _crt_return restores caller registers and returns $a0. */

	.data
	.align	2
	.globl	g_boot_saved_sp
g_boot_saved_sp:
	.word	0
	.globl	g_boot_saved_ra
g_boot_saved_ra:
	.word	0
	.globl	g_boot_saved_regs
g_boot_saved_regs:
	.space	32

	.text
	.align	2
	.globl	_start
/*
 * Saves the incoming context before handing control to _crt_start.
 * In: s0, s1, s2, s3, s4, s5, s6, s7, sp, ra
 * Out: none
 * Clobbers: at, v0, sp
 */
_start:
	la	$2, g_boot_saved_regs
	sw	$16, 0($2)
	sw	$17, 4($2)
	sw	$18, 8($2)
	sw	$19, 12($2)
	sw	$20, 16($2)
	sw	$21, 20($2)
	sw	$22, 24($2)
	sw	$23, 28($2)
	lw	$2, g_crt_stack_top
	sw	$29, g_boot_saved_sp
	beq	$2, $0, .Lkeep_stack
	move	$29, $2
.Lkeep_stack:
	sw	$31, g_boot_saved_ra
	j	_crt_start

	.globl	_crt_return
/*
 * Restores the saved context rather than returning on the current stack.
 * In: a0
 * Out: v0, s0, s1, s2, s3, s4, s5, s6, s7
 * Clobbers: sp, ra
 */
_crt_return:
	lw	$31, g_boot_saved_ra
	lw	$29, g_boot_saved_sp
	la	$2, g_boot_saved_regs
	lw	$16, 0($2)
	lw	$17, 4($2)
	lw	$18, 8($2)
	lw	$19, 12($2)
	lw	$20, 16($2)
	lw	$21, 20($2)
	lw	$22, 24($2)
	lw	$23, 28($2)
	move	$2, $4
	j	$31
