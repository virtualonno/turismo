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
	.globl	voice_release
voice_release:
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
	nor	$8, $0, $0
	sb	$8, 0($4)
	sw	$0, 20($2)
.Lrestore_state:
	jr	$31
	sb	$3, 4($2)
.Lret:
	jr	$31
	nop
	nop
	nop
	nop
