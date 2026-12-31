/* Word-loading MIPS strcpy from the Polyphony mini-CRT.
 * In: a0, a1
 * Out: v0
 * Clobbers: v1, a1, a2, a3
 */
	.text
	.set	noreorder
	.set	noat
	.set	nomacro
	.macro	crt_strcpy_body zero=$0,at=$1,v0=$2,v1=$3,a0=$4,a1=$5,a2=$6,a3=$7,t0=$8,t1=$9,t2=$10,t3=$11,t4=$12,t5=$13,t6=$14,t7=$15,s0=$16,s1=$17,s2=$18,s3=$19,s4=$20,s5=$21,s6=$22,s7=$23,t8=$24,t9=$25,k0=$26,k1=$27,gp=$28,sp=$29,fp=$30,ra=$31
	andi	\a3, \a1, 3
	subu	\a1, \a1, \a3
	addu	\v1, \a0, \zero
	lw	\a2, 0(\a1)
	addiu	\v0, \zero, 1
	beq	\a3, \v0, 2f
	addiu	\a1, \a1, 4
	addiu	\v0, \zero, 2
	beq	\a3, \v0, 3f
	addiu	\v0, \zero, 3
	beq	\a3, \v0, 4f
	srl	\v0, \a2, 24
1:	andi	\v0, \a2, 255
	sb	\v0, 0(\v1)
	beq	\v0, \zero, 5f
	addiu	\v1, \v1, 1
2:	srl	\v0, \a2, 8
	andi	\v0, \v0, 255
	sb	\v0, 0(\v1)
	beq	\v0, \zero, 5f
	addiu	\v1, \v1, 1
3:	srl	\v0, \a2, 16
	andi	\v0, \v0, 255
	sb	\v0, 0(\v1)
	beq	\v0, \zero, 5f
	addiu	\v1, \v1, 1
	srl	\v0, \a2, 24
4:	sb	\v0, 0(\v1)
	beq	\v0, \zero, 5f
	addiu	\v1, \v1, 1
	lw	\a2, 0(\a1)
	j	1b
	addiu	\a1, \a1, 4
5:	jr	\ra
	addu	\v0, \a0, \zero
	.endm
	.globl	crt_strcpy
crt_strcpy:
	crt_strcpy_body
