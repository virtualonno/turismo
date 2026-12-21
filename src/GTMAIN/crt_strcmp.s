/* Word-at-a-time MIPS strcmp from the Polyphony mini-CRT.
 * In: a0, a1
 * Out: v0
 * Clobbers: v1, a0, a1, a2, a3, t0, t1, t2, t3
 */
	.text
	.set	noreorder
	.set	noat
	.set	nomacro
	.globl	strcmp
strcmp:
	andi	$3, $4, 3
	subu	$9, $4, $3
	subu	$8, $5, $3
	sll	$3, $3, 3
	addiu	$2, $0, -1
	sllv	$2, $2, $3
	subu	$3, $4, $5
	andi	$3, $3, 3
	lw	$7, 0($9)
	bne	$3, $0, 2f
	nor	$2, $0, $2
	lw	$6, 0($8)
	j	3f
	or	$7, $7, $2
1:	j	8f
	addu	$2, $0, $0
2:	lwl	$6, 3($8)
	lwr	$6, 0($8)
	or	$7, $7, $2
3:	or	$6, $6, $2
	addiu	$9, $9, 4
	addiu	$8, $8, 4
	andi	$2, $7, 0xff
	andi	$4, $6, 0xff
	bne	$2, $4, 7f
	addu	$5, $0, $0
	lui	$11, 0x00ff
	lui	$10, 0xff00
4:	beq	$2, $0, 1b
	andi	$2, $7, 0xff00
	andi	$4, $6, 0xff00
	bne	$2, $4, 7f
	addiu	$5, $0, 1
	beq	$4, $0, 1b
	and	$2, $7, $11
	and	$4, $6, $11
	bne	$2, $4, 7f
	addiu	$5, $0, 2
	beq	$4, $0, 1b
	and	$2, $7, $10
	and	$4, $6, $10
	bne	$2, $4, 7f
	addiu	$5, $0, 3
	beq	$4, $0, 1b
	nop
	lw	$7, 0($9)
	bne	$3, $0, 5f
	nop
	lw	$6, 0($8)
	j	6f
	addiu	$9, $9, 4
5:	lwl	$6, 3($8)
	lwr	$6, 0($8)
	addiu	$9, $9, 4
6:	addiu	$8, $8, 4
	andi	$2, $7, 0xff
	andi	$4, $6, 0xff
	beq	$2, $4, 4b
	addu	$5, $0, $0
7:	addiu	$3, $0, 3
	subu	$3, $3, $5
	sll	$3, $3, 3
	subu	$2, $2, $4
	sllv	$2, $2, $3
	sra	$2, $2, 31
	ori	$2, $2, 1
8:	jr	$31
	nop
