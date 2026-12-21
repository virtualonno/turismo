/*
 * int voice_alloc(unsigned char prio)
 *
 * Allocates one of the 24 40-byte SPU voice slots in g_sound_voice_state
 * round-robin from last_voice (+0). First scans for an idle (active==0) slot
 * with +4==0. If full, the last eligible slot wins: the priority, trigger
 * and age comparisons all lead to .Lsteal_replace. Stealing detaches the
 * prior owner (*handle = -1).
 * Returns the claimed slot index (updating last_voice) or -1 if none available.
 *
 * Only a0 is an argument. The scan carries the candidate index, age,
 * trigger and priority in t5, t7, t8 and t9. Only a nonzero t6 makes
 * these values valid; the delay-slot copy of t5 is discarded on failure.
 * In: a0, t5, t7, t8, t9
 * Out: v0
 * Clobbers: at, v1, a1, a2, a3, t0, t1, t2, t3, t4, t5, t6, t7, t8, t9
 */
	.set	noreorder
	.set	noat
	.text
	.globl	voice_alloc
voice_alloc:
	lui	$7, %hi(g_sound_voice_state)
	addiu	$7, $7, %lo(g_sound_voice_state)
	lb	$2, 0($7)
	addiu	$6, $0, 23
	sll	$1, $2, 2
	addu	$1, $1, $2
	sll	$3, $1, 3
	addu	$3, $3, $7
	addiu	$3, $3, 8
	or	$5, $6, $0
.Lfree_loop:
	bne	$2, $6, .Lfree_chk
	addiu	$3, $3, 40
	addiu	$3, $7, 8
	nor	$2, $0, $0
.Lfree_chk:
	lbu	$8, 4($3)
	lbu	$9, 0($3)
	bne	$8, $0, .Lfree_next
	addiu	$2, $2, 1
	bne	$9, $0, .Lfree_next
	ori	$8, $0, 1
	sb	$8, 4($3)
	lbu	$9, 0($3)
	nop
	bne	$9, $0, .Lfree_unlock
	nop
.Ltake_free:
	sb	$4, 3($3)
	jr	$31
	sb	$2, 0($7)
.Lfree_unlock:
	sb	$0, 4($3)
.Lfree_next:
	bne	$5, $0, .Lfree_loop
	addiu	$5, $5, -1
	xor	$14, $14, $14
	addiu	$5, $0, 23
.Lsteal_loop:
	bne	$2, $6, .Lsteal_chk
	addiu	$3, $3, 40
	addiu	$3, $7, 8
	nor	$2, $0, $0
.Lsteal_chk:
	lbu	$8, 4($3)
	addiu	$2, $2, 1
	bne	$8, $0, .Lsteal_next
	ori	$9, $0, 1
	sb	$9, 4($3)
	lw	$8, 0($3)
	ori	$10, $0, 1
	andi	$9, $8, 0xff
	beq	$9, $0, .Ltake_free
	srl	$11, $8, 16
	bne	$9, $10, .Lsteal_unlock
	srl	$10, $8, 24
	sltu	$1, $10, $4
	bne	$1, $0, .Lsteal_unlock
	andi	$11, $11, 0xff
	bne	$11, $0, .Lsteal_cmp
	lw	$12, 24($3)
	lbu	$11, 6($3)
.Lsteal_cmp:
	beq	$14, $0, .Lsteal_best
	nop
	bne	$10, $25, .Lsteal_replace
	slt	$8, $11, $24
	bne	$8, $0, .Lsteal_replace
	sltu	$8, $15, $12
	bne	$8, $0, .Lsteal_replace
	nop
.Lsteal_replace:
	sb	$0, 4($14)
.Lsteal_best:
	or	$13, $2, $0
	or	$14, $3, $0
	or	$15, $12, $0
	or	$24, $11, $0
	beq	$0, $0, .Lsteal_next
	or	$25, $10, $0
.Lsteal_unlock:
	sb	$0, 4($3)
.Lsteal_next:
	bne	$5, $0, .Lsteal_loop
	addiu	$5, $5, -1
	bne	$14, $0, .Lcommit_steal
	or	$2, $13, $0
	jr	$31
	nor	$2, $0, $0
.Lcommit_steal:
	lw	$8, 20($14)
	nor	$9, $0, $0
	beq	$8, $0, .Lcommit_done
	lui	$10, 0x100
	sw	$0, 20($14)
	sb	$9, 0($8)
.Lcommit_done:
	ori	$10, $10, 1
	sw	$10, 4($14)
	jr	$31
	sb	$2, 0($7)
	nop
