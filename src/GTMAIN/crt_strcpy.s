/* Word-loading MIPS strcpy from the Polyphony mini-CRT.
 * In: a0, a1
 * Out: v0
 * Clobbers: v1, a1, a2, a3
 */
	.text
	.set	noreorder
	.set	noat
	.set	nomacro
	.globl	crt_strcpy
crt_strcpy:
	andi	$7, $5, 3
	subu	$5, $5, $7
	addu	$3, $4, $0
	lw	$6, 0($5)
	addiu	$2, $0, 1
	beq	$7, $2, 2f
	addiu	$5, $5, 4
	addiu	$2, $0, 2
	beq	$7, $2, 3f
	addiu	$2, $0, 3
	beq	$7, $2, 4f
	srl	$2, $6, 24
1:	andi	$2, $6, 0xff
	sb	$2, 0($3)
	beq	$2, $0, 5f
	addiu	$3, $3, 1
2:	srl	$2, $6, 8
	andi	$2, $2, 0xff
	sb	$2, 0($3)
	beq	$2, $0, 5f
	addiu	$3, $3, 1
3:	srl	$2, $6, 16
	andi	$2, $2, 0xff
	sb	$2, 0($3)
	beq	$2, $0, 5f
	addiu	$3, $3, 1
	srl	$2, $6, 24
4:	sb	$2, 0($3)
	beq	$2, $0, 5f
	addiu	$3, $3, 1
	lw	$6, 0($5)
	j	1b
	addiu	$5, $5, 4
5:	jr	$31
	addu	$2, $4, $0
