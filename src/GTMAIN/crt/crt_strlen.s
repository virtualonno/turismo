	.text
	.set	noreorder
	.set	noat
	.set	nomacro
	.globl	crt_strlen
	.macro	strlen_body zero=$0,at=$1,v0=$2,v1=$3,a0=$4,a1=$5,a2=$6,a3=$7,t0=$8,t1=$9,t2=$10,t3=$11,t4=$12,t5=$13,t6=$14,t7=$15,s0=$16,s1=$17,s2=$18,s3=$19,s4=$20,s5=$21,s6=$22,s7=$23,t8=$24,t9=$25,k0=$26,k1=$27,gp=$28,sp=$29,fp=$30,ra=$31
/* Word-at-a-time MIPS strlen from the Polyphony mini-CRT.
 * In: a0
 * Out: v0
 * Clobbers: v1, a0, a1, a2, a3, t0, t1
 */
crt_strlen:
	addiu	\v0, \zero, -4
	and	\a3, \a0, \v0
	lw	\a1, 0(\a3)
	subu	\a2, \a3, \a0
	lui	\t1, 255
	lui	\t0, 65280
	andi	\a0, \a0, 3
	sll	\a0, \a0, 3
	addiu	\v0, \zero, -1
	sllv	\v0, \v0, \a0
	nor	\v0, \zero, \v0
	or	\a1, \a1, \v0
1:	andi	\v0, \a1, 255
	bne	\v0, \zero, 2f
	andi	\v1, \a1, 65280
	jr	\ra
	addiu	\v0, \a2, 0
2:	bne	\v1, \zero, 3f
	and	\v0, \a1, \t1
	jr	\ra
	addiu	\v0, \a2, 1
3:	bne	\v0, \zero, 4f
	and	\v1, \a1, \t0
	jr	\ra
	addiu	\v0, \a2, 2
4:	bne	\v1, \zero, 5f
	addiu	\a3, \a3, 4
	jr	\ra
	addiu	\v0, \a2, 3
5:	lw	\a1, 0(\a3)
	j	1b
	addiu	\a2, \a2, 4
	.endm
	.globl	strlen
strlen:
	strlen_body
