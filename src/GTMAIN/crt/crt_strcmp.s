/* Word-at-a-time MIPS strcmp from the Polyphony mini-CRT.
 * In: a0, a1
 * Out: v0
 * Clobbers: v1, a0, a1, a2, a3, t0, t1, t2, t3
 */
	.text
	.set	noreorder
	.set	noat
	.set	nomacro
	.macro	strcmp_body zero=$0,at=$1,v0=$2,v1=$3,a0=$4,a1=$5,a2=$6,a3=$7,t0=$8,t1=$9,t2=$10,t3=$11,t4=$12,t5=$13,t6=$14,t7=$15,s0=$16,s1=$17,s2=$18,s3=$19,s4=$20,s5=$21,s6=$22,s7=$23,t8=$24,t9=$25,k0=$26,k1=$27,gp=$28,sp=$29,fp=$30,ra=$31
	andi	\v1, \a0, 3
	subu	\t1, \a0, \v1
	subu	\t0, \a1, \v1
	sll	\v1, \v1, 3
	addiu	\v0, \zero, -1
	sllv	\v0, \v0, \v1
	subu	\v1, \a0, \a1
	andi	\v1, \v1, 3
	lw	\a3, 0(\t1)
	bne	\v1, \zero, 2f
	nor	\v0, \zero, \v0
	lw	\a2, 0(\t0)
	j	3f
	or	\a3, \a3, \v0
1:	j	8f
	addu	\v0, \zero, \zero
2:	lwl	\a2, 3(\t0)
	lwr	\a2, 0(\t0)
	or	\a3, \a3, \v0
3:	or	\a2, \a2, \v0
	addiu	\t1, \t1, 4
	addiu	\t0, \t0, 4
	andi	\v0, \a3, 255
	andi	\a0, \a2, 255
	bne	\v0, \a0, 7f
	addu	\a1, \zero, \zero
	lui	\t3, 255
	lui	\t2, 65280
4:	beq	\v0, \zero, 1b
	andi	\v0, \a3, 65280
	andi	\a0, \a2, 65280
	bne	\v0, \a0, 7f
	addiu	\a1, \zero, 1
	beq	\a0, \zero, 1b
	and	\v0, \a3, \t3
	and	\a0, \a2, \t3
	bne	\v0, \a0, 7f
	addiu	\a1, \zero, 2
	beq	\a0, \zero, 1b
	and	\v0, \a3, \t2
	and	\a0, \a2, \t2
	bne	\v0, \a0, 7f
	addiu	\a1, \zero, 3
	beq	\a0, \zero, 1b
	nop
	lw	\a3, 0(\t1)
	bne	\v1, \zero, 5f
	nop
	lw	\a2, 0(\t0)
	j	6f
	addiu	\t1, \t1, 4
5:	lwl	\a2, 3(\t0)
	lwr	\a2, 0(\t0)
	addiu	\t1, \t1, 4
6:	addiu	\t0, \t0, 4
	andi	\v0, \a3, 255
	andi	\a0, \a2, 255
	beq	\v0, \a0, 4b
	addu	\a1, \zero, \zero
7:	addiu	\v1, \zero, 3
	subu	\v1, \v1, \a1
	sll	\v1, \v1, 3
	subu	\v0, \v0, \a0
	sllv	\v0, \v0, \v1
	sra	\v0, \v0, 31
	ori	\v0, \v0, 1
8:	jr	\ra
	nop
	.endm
	.globl	strcmp
strcmp:
	strcmp_body
