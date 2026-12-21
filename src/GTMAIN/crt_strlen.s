	.text
	.set	noreorder
	.set	noat
	.set	nomacro
	.globl	crt_strlen
	.globl	strlen
strlen:
/* Word-at-a-time MIPS strlen from the Polyphony mini-CRT.
 * In: a0
 * Out: v0
 * Clobbers: v1, a0, a1, a2, a3, t0, t1
 */
crt_strlen:
	addiu	$2, $0, -4
	and	$7, $4, $2
	lw	$5, 0($7)
	subu	$6, $7, $4
	lui	$9, 0x00ff
	lui	$8, 0xff00
	andi	$4, $4, 3
	sll	$4, $4, 3
	addiu	$2, $0, -1
	sllv	$2, $2, $4
	nor	$2, $0, $2
	or	$5, $5, $2
1:	andi	$2, $5, 0xff
	bne	$2, $0, 2f
	andi	$3, $5, 0xff00
	jr	$31
	addiu	$2, $6, 0
2:	bne	$3, $0, 3f
	and	$2, $5, $9
	jr	$31
	addiu	$2, $6, 1
3:	bne	$2, $0, 4f
	and	$3, $5, $8
	jr	$31
	addiu	$2, $6, 2
4:	bne	$3, $0, 5f
	addiu	$7, $7, 4
	jr	$31
	addiu	$2, $6, 3
5:	lw	$5, 0($7)
	j	1b
	addiu	$6, $6, 4
