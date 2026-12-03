/*
 * void sound_stop_all_if_initialized(void)
 * void sound_stop_all(void)
 *
 * Silences all 24 SPU voice slots in g_gtmain_spu_voice_pool: pauses driver
 * tick via sound_initialized, clears each 40-byte slot (dirty=2, vol=0, stop=1,
 * trig=0, active=0) and detaches owner handles (*handle = -1), flushes via
 * sound_flush_voices, and restores sound_initialized.
 */
	.set	noreorder
	.set	noat
	.text
	.globl	sound_stop_all_if_initialized
sound_stop_all_if_initialized:
	lui	$14, %hi(sound_initialized)
	lw	$14, %lo(sound_initialized)($14)
	addiu	$29, $29, -24
	beq	$14, $0, .Lif_init_ret
	sw	$31, 20($29)
	jal	sound_stop_all
	nop
.Lif_init_ret:
	lw	$31, 20($29)
	addiu	$29, $29, 24
	jr	$31
	nop
	.globl	sound_stop_all
sound_stop_all:
	lui	$10, %hi(sound_initialized)
	addiu	$10, $10, %lo(sound_initialized)
	addiu	$29, $29, -32
	lw	$9, 0($10)
	lui	$2, %hi(g_gtmain_spu_voice_pool)
	sw	$31, 20($29)
	sw	$0, 0($10)
	addiu	$2, $2, %lo(g_gtmain_spu_voice_pool)
	or	$3, $0, $0
	addiu	$8, $0, 24
	addiu	$7, $0, -1
	addiu	$6, $0, 1
	addiu	$5, $0, 2
.Lvoice_loop:
	lw	$4, 20($2)
	sb	$5, 5($2)
	sw	$0, 8($2)
	sb	$6, 7($2)
	sb	$0, 6($2)
	sb	$0, 4($2)
	beq	$4, $0, .Lvoice_next
	sb	$0, 0($2)
	sb	$7, 0($4)
	sw	$0, 20($2)
.Lvoice_next:
	addiu	$3, $3, 1
	bne	$3, $8, .Lvoice_loop
	addiu	$2, $2, 40
	jal	sound_flush_voices
	sw	$9, 28($29)
	lw	$9, 28($29)
	lw	$31, 20($29)
	lui	$10, %hi(sound_initialized)
	addiu	$10, $10, %lo(sound_initialized)
	addiu	$29, $29, 32
	jr	$31
	sw	$9, 0($10)
	nop
	nop
