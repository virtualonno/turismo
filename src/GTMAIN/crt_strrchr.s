/* Word-loading MIPS strrchr from the Polyphony mini-CRT.
 * In: a0, a1
 * Out: v0
 * Clobbers: v1, a0, a1, a2, a3, t0, t1, t2, t3
 */
	.text
	.set	noreorder
	.set	noat
	.set	nomacro
	.globl	crt_strrchr
crt_strrchr:
	addu	$7, $0, $0
	andi	$8, $4, 3
	subu	$6, $4, $8
	lw	$3, 0($6)
	addiu	$6, $6, 4
	andi	$5, $5, 0xff
	sll	$11, $5, 8
	sll	$10, $5, 16
	addiu	$2, $0, 1
	beq	$8, $2, 3f
	sll	$9, $5, 24
	addiu	$2, $0, 2
	beq	$8, $2, 5f
	addiu	$2, $0, 3
	beq	$8, $2, 7f
	lui	$2, 0xff00
1:	andi	$2, $3, 0xff
	bne	$2, $5, 2f
	nop
	addu	$7, $4, $0
2:	beq	$2, $0, 9f
	addiu	$4, $4, 1
3:	andi	$2, $3, 0xff00
	bne	$2, $11, 4f
	nop
	addu	$7, $4, $0
4:	beq	$2, $0, 9f
	addiu	$4, $4, 1
5:	lui	$2, 0x00ff
	and	$2, $3, $2
	bne	$2, $10, 6f
	nop
	addu	$7, $4, $0
6:	beq	$2, $0, 9f
	addiu	$4, $4, 1
	lui	$2, 0xff00
7:	and	$2, $3, $2
	bne	$2, $9, 8f
	nop
	addu	$7, $4, $0
8:	beq	$2, $0, 9f
	addiu	$4, $4, 1
	lw	$3, 0($6)
	j	1b
	addiu	$6, $6, 4
9:	jr	$31
	addu	$2, $7, $0
