/*
 * void voice_release(signed char *handle)
 *
 * Detaches owner handle from its 40-byte slot in g_sound_voices:
 * returns immediately if *handle < 0; otherwise saves and sets +4=1, verifies
 * owner (+20 == handle), sets *handle = -1 and clears +20 on match, and
 * restores the saved +4 byte on either outcome.
 *
 * In: a0
 * Out: none
 * Clobbers: at, v0, v1, t0
 */
	.set	noreorder
	.set	noat
	.text
	.macro	voice_release_body zero=$0,at=$1,v0=$2,v1=$3,a0=$4,a1=$5,a2=$6,a3=$7,t0=$8,t1=$9,t2=$10,t3=$11,t4=$12,t5=$13,t6=$14,t7=$15,s0=$16,s1=$17,s2=$18,s3=$19,s4=$20,s5=$21,s6=$22,s7=$23,t8=$24,t9=$25,k0=$26,k1=$27,gp=$28,sp=$29,fp=$30,ra=$31
	lb	\v0, 0(\a0)
	lui	\v1, %hi(g_sound_voice_state + 8)
	bltz	\v0, .Lret
	addiu	\v1, \v1, %lo(g_sound_voice_state + 8)
	sll	\at, \v0, 2
	addu	\at, \at, \v0
	sll	\v0, \at, 3
	addu	\v0, \v0, \v1
	addiu	\t0, \zero, 1
	lbu	\v1, 4(\v0)
	sb	\t0, 4(\v0)
	lw	\t0, 20(\v0)
	nop
	bne	\t0, \a0, .Lrestore_state
	nor	\t0, \zero, \zero
	sb	\t0, 0(\a0)
	sw	\zero, 20(\v0)
.Lrestore_state:
	jr	\ra
	sb	\v1, 4(\v0)
.Lret:
	jr	\ra
	nop
	nop
	nop
	nop
	.endm
	.globl	voice_release
voice_release:
	voice_release_body
