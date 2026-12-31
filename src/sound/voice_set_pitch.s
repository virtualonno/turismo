/*
 * void voice_set_pitch(signed char *handle, unsigned short pitch)
 *
 * Stages a pitch update in the 40-byte slot of g_sound_voices indexed
 * by *handle: a negative signed slot returns immediately; otherwise saves and
 * sets the state byte at +4, checks owner (+20 == handle), and on a match sets
 * +4=2, stores pitch (+12), and sets pending bit 0 (+5 |= 1). Restores the
 * saved +4 byte on either outcome (SPU pitch is written on the driver tick).
 *
 * In: a0, a1
 * Out: none
 * Clobbers: at, v0, v1, t0, t1
 */
	.set	noreorder
	.set	noat
	.text
	.macro	voice_set_pitch_body zero=$0,at=$1,v0=$2,v1=$3,a0=$4,a1=$5,a2=$6,a3=$7,t0=$8,t1=$9,t2=$10,t3=$11,t4=$12,t5=$13,t6=$14,t7=$15,s0=$16,s1=$17,s2=$18,s3=$19,s4=$20,s5=$21,s6=$22,s7=$23,t8=$24,t9=$25,k0=$26,k1=$27,gp=$28,sp=$29,fp=$30,ra=$31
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
	ori	\t1, \zero, 2
	sb	\t1, 4(\v0)
	lbu	\t1, 5(\v0)
	sh	\a1, 12(\v0)
	ori	\t1, \t1, 1
	sb	\t1, 5(\v0)
.Lrestore_state:
	jr	\ra
	sb	\v1, 4(\v0)
.Lret:
	jr	\ra
	nop
	.endm
	.globl	voice_set_pitch
voice_set_pitch:
	voice_set_pitch_body
