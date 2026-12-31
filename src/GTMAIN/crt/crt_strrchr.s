/* Word-loading MIPS strrchr from the Polyphony mini-CRT.
 * In: a0, a1
 * Out: v0
 * Clobbers: v1, a0, a1, a2, a3, t0, t1, t2, t3
 */
	.text
	.set	noreorder
	.set	noat
	.set	nomacro
	.macro	crt_strrchr_body zero=$0,at=$1,v0=$2,v1=$3,a0=$4,a1=$5,a2=$6,a3=$7,t0=$8,t1=$9,t2=$10,t3=$11,t4=$12,t5=$13,t6=$14,t7=$15,s0=$16,s1=$17,s2=$18,s3=$19,s4=$20,s5=$21,s6=$22,s7=$23,t8=$24,t9=$25,k0=$26,k1=$27,gp=$28,sp=$29,fp=$30,ra=$31
	addu	\a3, \zero, \zero
	andi	\t0, \a0, 3
	subu	\a2, \a0, \t0
	lw	\v1, 0(\a2)
	addiu	\a2, \a2, 4
	andi	\a1, \a1, 255
	sll	\t3, \a1, 8
	sll	\t2, \a1, 16
	addiu	\v0, \zero, 1
	beq	\t0, \v0, 3f
	sll	\t1, \a1, 24
	addiu	\v0, \zero, 2
	beq	\t0, \v0, 5f
	addiu	\v0, \zero, 3
	beq	\t0, \v0, 7f
	lui	\v0, 65280
1:	andi	\v0, \v1, 255
	bne	\v0, \a1, 2f
	nop
	addu	\a3, \a0, \zero
2:	beq	\v0, \zero, 9f
	addiu	\a0, \a0, 1
3:	andi	\v0, \v1, 65280
	bne	\v0, \t3, 4f
	nop
	addu	\a3, \a0, \zero
4:	beq	\v0, \zero, 9f
	addiu	\a0, \a0, 1
5:	lui	\v0, 255
	and	\v0, \v1, \v0
	bne	\v0, \t2, 6f
	nop
	addu	\a3, \a0, \zero
6:	beq	\v0, \zero, 9f
	addiu	\a0, \a0, 1
	lui	\v0, 65280
7:	and	\v0, \v1, \v0
	bne	\v0, \t1, 8f
	nop
	addu	\a3, \a0, \zero
8:	beq	\v0, \zero, 9f
	addiu	\a0, \a0, 1
	lw	\v1, 0(\a2)
	j	1b
	addiu	\a2, \a2, 4
9:	jr	\ra
	addu	\v0, \a3, \zero
	.endm
	.globl	crt_strrchr
crt_strrchr:
	crt_strrchr_body
