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
	.globl	voice_set_reverb
voice_set_reverb:
	lb	$2, 0($4)
	lui	$7, %hi(g_sound_voice_state)
	bltz	$2, .Lret
	addiu	$7, $7, %lo(g_sound_voice_state)
	sll	$1, $2, 2
	addu	$1, $1, $2
	addiu	$3, $7, 8
	sll	$2, $1, 3
	addu	$2, $2, $3
	addiu	$8, $0, 1
	lbu	$3, 4($2)
	sb	$8, 4($2)
	lw	$8, 20($2)
	addiu	$9, $0, 2
	bne	$8, $4, .Lrestore_state
	ori	$8, $0, 1
	sb	$5, 36($2)
	sb	$8, 2($7)
.Lrestore_state:
	jr	$31
	sb	$3, 4($2)
.Lret:
	jr	$31
	nop
	nop
	nop
