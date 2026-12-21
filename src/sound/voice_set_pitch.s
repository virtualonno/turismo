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
	.globl	voice_set_pitch
voice_set_pitch:
	lb	$2, 0($4)
	lui	$3, %hi(g_sound_voices)
	bltz	$2, .Lret
	addiu	$3, $3, %lo(g_sound_voices)
	sll	$1, $2, 2
	addu	$1, $1, $2
	sll	$2, $1, 3
	addu	$2, $2, $3
	addiu	$8, $0, 1
	lbu	$3, 4($2)
	sb	$8, 4($2)
	lw	$8, 20($2)
	nop
	bne	$8, $4, .Lrestore_state
	ori	$9, $0, 2
	sb	$9, 4($2)
	lbu	$9, 5($2)
	sh	$5, 12($2)
	ori	$9, $9, 1
	sb	$9, 5($2)
.Lrestore_state:
	jr	$31
	sb	$3, 4($2)
.Lret:
	jr	$31
	nop
