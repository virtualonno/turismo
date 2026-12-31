/*
 * void voice_set_reverb(signed char *handle, unsigned char rev)
 *
 * Stages a reverb-enable flag update on the 40-byte slot in
 * g_sound_voice_state indexed by *handle: returns immediately if
 * *handle < 0; otherwise saves and sets +4=1, verifies owner (+20 == handle),
 * writes rev to +36 and marks dirty_rev (+2) = 1 on match, and restores the
 * saved +4 byte on either outcome.
 *
 * In: a0, a1
 * Out: none
 * Clobbers: at, v0, v1, a3, t0, t1
 */
	.set	noreorder
	.set	noat
	.text
	.macro	voice_set_reverb_body zero=$0,at=$1,v0=$2,v1=$3,a0=$4,a1=$5,a2=$6,a3=$7,t0=$8,t1=$9,t2=$10,t3=$11,t4=$12,t5=$13,t6=$14,t7=$15,s0=$16,s1=$17,s2=$18,s3=$19,s4=$20,s5=$21,s6=$22,s7=$23,t8=$24,t9=$25,k0=$26,k1=$27,gp=$28,sp=$29,fp=$30,ra=$31
	lb	\v0, 0(\a0)
	lui	\a3, %hi(g_sound_voice_state)
	bltz	\v0, .Lret
	addiu	\a3, \a3, %lo(g_sound_voice_state)
	sll	\at, \v0, 2
	addu	\at, \at, \v0
	addiu	\v1, \a3, 8
	sll	\v0, \at, 3
	addu	\v0, \v0, \v1
	addiu	\t0, \zero, 1
	lbu	\v1, 4(\v0)
	sb	\t0, 4(\v0)
	lw	\t0, 20(\v0)
	addiu	\t1, \zero, 2
	bne	\t0, \a0, .Lrestore_state
	ori	\t0, \zero, 1
	sb	\a1, 36(\v0)
	sb	\t0, 2(\a3)
.Lrestore_state:
	jr	\ra
	sb	\v1, 4(\v0)
.Lret:
	jr	\ra
	nop
	nop
	nop
	.endm
	.globl	voice_set_reverb
voice_set_reverb:
	voice_set_reverb_body
