/*
 * void voice_start(int voice_idx, const struct VoiceDesc *desc)
 *
 * Stages playback in the 40-byte voice slot voice_idx of g_sound_voice_state:
 * sets +4=2, clears playing/age/elapsed, copies vol/pitch/ssa/adsr from desc,
 * computes timer = desc->length * scale, stores rev = desc->rev & 1, sets
 * dirty_rev = 1 (+2), and writes 0x00010700 to +4 (lock=0, dirty=7, trig=1).
 *
 * In: a0, a1
 * Out: none
 * Clobbers: at, a0, a2, t0, t1, t2, t3, t4, hi, lo
 */
	.set	noreorder
	.set	noat
	.text
	.globl	voice_start
voice_start:
	lui	$6, %hi(g_sound_voice_state)
	addiu	$6, $6, %lo(g_sound_voice_state)
	addiu	$8, $6, 8
	sll	$1, $4, 2
	addu	$1, $1, $4
	sll	$4, $1, 3
	addu	$4, $4, $8
	addiu	$8, $0, 2
	sb	$8, 4($4)
	lhu	$8, 12($5)
	lhu	$9, 6($6)
	sb	$0, 1($4)
	multu	$8, $9
	sw	$0, 24($4)
	sw	$0, 32($4)
	lw	$8, 0($5)
	lw	$9, 4($5)
	lw	$10, 8($5)
	mflo	$11
	lb	$12, 15($5)
	sw	$8, 8($4)
	sw	$9, 12($4)
	sw	$10, 16($4)
	sw	$11, 28($4)
	andi	$8, $12, 1
	sb	$8, 36($4)
	addiu	$8, $0, 1
	sb	$8, 2($6)
	lui	$8, 0x1
	ori	$8, $8, 0x700
	jr	$31
	sw	$8, 4($4)
