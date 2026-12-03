/* Polyphony mini-CRT exit, prebuilt libgcc global constructors/destructors, and runtime state for GTOS. */

	.rdata
	.align	2
	.globl	_crt_buf_size
_crt_buf_size:
	.word	0x4000

	.data
	.align	2
	.globl	g_crt_stack_top
g_crt_stack_top:
	.word	0
	.globl	g_crt_heap_cur
g_crt_heap_cur:
	.word	0
	.globl	g_crt_heap_end
g_crt_heap_end:
	.word	0
	.globl	errno
	.globl	g_crt_cwd_buf
errno:
g_crt_cwd_buf:
	.word	0
	/* 64-bit decimal powers 10^18 down to 10^0 (little-endian low, high word pairs). */
	.globl	k_gtmain_crt_pow10_u64_table
k_gtmain_crt_pow10_u64_table:
	.word	0xa7640000, 0x0de0b6b3
	.word	0x5d8a0000, 0x01634578
	.word	0x6fc10000, 0x002386f2
	.word	0xa4c68000, 0x00038d7e
	.word	0x107a4000, 0x00005af3
	.word	0x4e72a000, 0x00000918
	.word	0xd4a51000, 0x000000e8
	.word	0x4876e800, 0x00000017
	.word	0x540be400, 0x00000002
	.word	0x3b9aca00, 0x00000000
	.word	0x05f5e100, 0x00000000
	.word	0x00989680, 0x00000000
	.word	0x000f4240, 0x00000000
	.word	0x000186a0, 0x00000000
	.word	0x00002710, 0x00000000
	.word	0x000003e8, 0x00000000
	.word	0x00000064, 0x00000000
	.word	0x0000000a, 0x00000000
	.word	0x00000001, 0x00000000
	.globl	g_crt_heap_buf
g_crt_heap_buf:
	.word	0x00010000
	.globl	g_gtmain_crt_atexit_initialized
g_gtmain_crt_atexit_initialized:
	.word	0

	.bss
	.align	2
s_initialized:
	.space	16
	.globl	g_gtmain_sprintf_cursor
g_gtmain_sprintf_cursor:
	.space	4

	.comm	__CTOR_LIST__, 8

	.text
	.align	2
	.set	noreorder
	.set	noat

	.globl	crt_exit
crt_exit:
	addiu	$sp, $sp, -24
	sw	$16, 16($sp)
	sw	$31, 20($sp)
	jal	__do_global_dtors
	move	$16, $4
	jal	_crt_exit
	move	$4, $16
	lw	$31, 20($sp)
	lw	$16, 16($sp)
	addiu	$sp, $sp, 24
	jr	$31
	nop

	.globl	__do_global_dtors
__do_global_dtors:
	addiu	$sp, $sp, -24
	sw	$16, 16($sp)
	lui	$16, %hi(__DTOR_LIST__)
	addiu	$16, $16, %lo(__DTOR_LIST__)
	sw	$31, 20($sp)
	lw	$2, 0($16)
	nop
	beq	$2, $0, .Ldtor_done
	nop
.Ldtor_loop:
	lw	$2, 0($16)
	nop
	jalr	$2
	addiu	$16, $16, 4
	lw	$2, 0($16)
	nop
	bne	$2, $0, .Ldtor_loop
	nop
.Ldtor_done:
	lw	$31, 20($sp)
	lw	$16, 16($sp)
	addiu	$sp, $sp, 24
	jr	$31
	nop

	.globl	__do_global_ctors
__do_global_ctors:
	addiu	$sp, $sp, -32
	sw	$31, 24($sp)
	sw	$17, 20($sp)
	sw	$16, 16($sp)
	lui	$3, %hi(__CTOR_LIST__)
	addiu	$3, $3, %lo(__CTOR_LIST__)
	lw	$4, 0($3)
	addiu	$2, $0, -1
	bne	$4, $2, .Lctor_run
	move	$17, $4
	lui	$2, %hi(__CTOR_LIST__+4)
	lw	$2, %lo(__CTOR_LIST__+4)($2)
	nop
	beq	$2, $0, .Lctor_count_done
	move	$4, $0
	addiu	$3, $3, 4
.Lctor_count_loop:
	addiu	$3, $3, 4
	lw	$2, 0($3)
	nop
	bne	$2, $0, .Lctor_count_loop
	addiu	$4, $4, 1
.Lctor_count_done:
	move	$17, $4
.Lctor_run:
	beq	$17, $0, .Lctor_done
	sll	$2, $17, 2
	lui	$3, %hi(__CTOR_LIST__)
	addiu	$3, $3, %lo(__CTOR_LIST__)
	addu	$16, $2, $3
.Lctor_loop:
	lw	$2, 0($16)
	addiu	$16, $16, -4
	jalr	$2
	addiu	$17, $17, -1
	bne	$17, $0, .Lctor_loop
	nop
.Lctor_done:
	lw	$31, 24($sp)
	lw	$17, 20($sp)
	lw	$16, 16($sp)
	addiu	$sp, $sp, 32
	jr	$31
	nop

	.globl	__main
__main:
	lui	$2, %hi(s_initialized)
	lw	$2, %lo(s_initialized)($2)
	addiu	$sp, $sp, -24
	bne	$2, $0, .Lmain_done
	sw	$31, 16($sp)
	addiu	$2, $0, 1
	lui	$1, %hi(s_initialized)
	sw	$2, %lo(s_initialized)($1)
	jal	__do_global_ctors
	nop
.Lmain_done:
	lw	$31, 16($sp)
	addiu	$sp, $sp, 24
	jr	$31
	nop
	nop
