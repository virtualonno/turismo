/*
 * void voice_set_volume(signed char *handle, const struct VolPair *vol)
 *
 * Stages a stereo L/R volume update in the 40-byte slot of
 * g_sound_voices indexed by *handle: returns immediately if
 * *handle < 0; otherwise saves and sets +4=1, verifies owner (+20 == handle),
 * sets +4=2, copies the 32-bit volume word to +8, sets pending bit 1 (+5 |= 2),
 * and restores the saved +4 byte on either outcome.
 *
 * In: a0, a1
 * Out: none
 * Clobbers: at, v0, v1, a1, t0, t1
 */
	.set	noreorder
	.set	noat
	.text
	.globl	voice_set_volume
voice_set_volume:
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
	addiu	$9, $0, 2
	bne	$8, $4, .Lrestore_state
	lw	$5, 0($5)
	sb	$9, 4($2)
	lbu	$9, 5($2)
	sw	$5, 8($2)
	ori	$9, $9, 2
	sb	$9, 5($2)
.Lrestore_state:
	jr	$31
	sb	$3, 4($2)
.Lret:
	jr	$31
	nop
