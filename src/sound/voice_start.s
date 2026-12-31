/*
 * void voice_start(int voice_idx, const struct VoiceDesc *desc)
 *
 * Stages playback in the 40-byte voice slot voice_idx of g_sound_voice_state:
 * sets +4=2, clears playing/age/elapsed, copies vol/pitch/ssa/adsr from desc,
 * computes timer = desc->length * scale, stores rev = desc->rev & 1, sets
 * dirty_rev = 1 (+2), and writes 67328 to +4 (lock=0, dirty=7, trig=1).
 *
 * In: a0, a1
 * Out: none
 * Clobbers: at, a0, a2, t0, t1, t2, t3, t4, hi, lo
 */
	.set	noreorder
	.set	noat
	.text
	.macro	voice_start_body zero=$0,at=$1,v0=$2,v1=$3,a0=$4,a1=$5,a2=$6,a3=$7,t0=$8,t1=$9,t2=$10,t3=$11,t4=$12,t5=$13,t6=$14,t7=$15,s0=$16,s1=$17,s2=$18,s3=$19,s4=$20,s5=$21,s6=$22,s7=$23,t8=$24,t9=$25,k0=$26,k1=$27,gp=$28,sp=$29,fp=$30,ra=$31
	lui	\a2, %hi(g_sound_voice_state)
	addiu	\a2, \a2, %lo(g_sound_voice_state)
	addiu	\t0, \a2, 8
	sll	\at, \a0, 2
	addu	\at, \at, \a0
	sll	\a0, \at, 3
	addu	\a0, \a0, \t0
	addiu	\t0, \zero, 2
	sb	\t0, 4(\a0)
	lhu	\t0, 12(\a1)
	lhu	\t1, 6(\a2)
	sb	\zero, 1(\a0)
	multu	\t0, \t1
	sw	\zero, 24(\a0)
	sw	\zero, 32(\a0)
	lw	\t0, 0(\a1)
	lw	\t1, 4(\a1)
	lw	\t2, 8(\a1)
	mflo	\t3
	lb	\t4, 15(\a1)
	sw	\t0, 8(\a0)
	sw	\t1, 12(\a0)
	sw	\t2, 16(\a0)
	sw	\t3, 28(\a0)
	andi	\t0, \t4, 1
	sb	\t0, 36(\a0)
	addiu	\t0, \zero, 1
	sb	\t0, 2(\a2)
	lui	\t0, 1
	ori	\t0, \t0, 1792
	jr	\ra
	sw	\t0, 4(\a0)
	.endm
	.globl	voice_start
voice_start:
	voice_start_body
