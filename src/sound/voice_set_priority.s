/*
 * void voice_set_priority(signed char *handle, unsigned char prio)
 *
 * Updates priority (+3) on the 40-byte slot in g_sound_voice_state
 * indexed by *handle: returns immediately if *handle < 0; otherwise saves and
 * sets +4=1, verifies owner (+20 == handle), writes prio to +3 on match, and
 * restores the saved +4 byte on either outcome.
 *
 * In: a0, a1
 * Out: none
 * Clobbers: at, v0, v1, a3, t0
 */
	.set	noreorder
	.set	noat
	.text
	.globl	voice_set_priority
voice_set_priority:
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
	nop
	bne	$8, $4, .Lrestore_state
	nop
	sb	$5, 3($2)
.Lrestore_state:
	jr	$31
	sb	$3, 4($2)
.Lret:
	jr	$31
	nop
	nop
	nop
	nop
