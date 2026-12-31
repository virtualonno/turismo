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
	.macro	voice_alloc_body zero=$0,at=$1,v0=$2,v1=$3,a0=$4,a1=$5,a2=$6,a3=$7,t0=$8,t1=$9,t2=$10,t3=$11,t4=$12,t5=$13,t6=$14,t7=$15,s0=$16,s1=$17,s2=$18,s3=$19,s4=$20,s5=$21,s6=$22,s7=$23,t8=$24,t9=$25,k0=$26,k1=$27,gp=$28,sp=$29,fp=$30,ra=$31
	lui	\a3, %hi(g_sound_voice_state)
	addiu	\a3, \a3, %lo(g_sound_voice_state)
	lb	\v0, 0(\a3)
	addiu	\a2, \zero, 23
	sll	\at, \v0, 2
	addu	\at, \at, \v0
	sll	\v1, \at, 3
	addu	\v1, \v1, \a3
	addiu	\v1, \v1, 8
	or	\a1, \a2, \zero
.Lfree_loop:
	bne	\v0, \a2, .Lfree_chk
	addiu	\v1, \v1, 40
	addiu	\v1, \a3, 8
	nor	\v0, \zero, \zero
.Lfree_chk:
	lbu	\t0, 4(\v1)
	lbu	\t1, 0(\v1)
	bne	\t0, \zero, .Lfree_next
	addiu	\v0, \v0, 1
	bne	\t1, \zero, .Lfree_next
	ori	\t0, \zero, 1
	sb	\t0, 4(\v1)
	lbu	\t1, 0(\v1)
	nop
	bne	\t1, \zero, .Lfree_unlock
	nop
.Ltake_free:
	sb	\a0, 3(\v1)
	jr	\ra
	sb	\v0, 0(\a3)
.Lfree_unlock:
	sb	\zero, 4(\v1)
.Lfree_next:
	bne	\a1, \zero, .Lfree_loop
	addiu	\a1, \a1, -1
	xor	\t6, \t6, \t6
	addiu	\a1, \zero, 23
.Lsteal_loop:
	bne	\v0, \a2, .Lsteal_chk
	addiu	\v1, \v1, 40
	addiu	\v1, \a3, 8
	nor	\v0, \zero, \zero
.Lsteal_chk:
	lbu	\t0, 4(\v1)
	addiu	\v0, \v0, 1
	bne	\t0, \zero, .Lsteal_next
	ori	\t1, \zero, 1
	sb	\t1, 4(\v1)
	lw	\t0, 0(\v1)
	ori	\t2, \zero, 1
	andi	\t1, \t0, 255
	beq	\t1, \zero, .Ltake_free
	srl	\t3, \t0, 16
	bne	\t1, \t2, .Lsteal_unlock
	srl	\t2, \t0, 24
	sltu	\at, \t2, \a0
	bne	\at, \zero, .Lsteal_unlock
	andi	\t3, \t3, 255
	bne	\t3, \zero, .Lsteal_cmp
	lw	\t4, 24(\v1)
	lbu	\t3, 6(\v1)
.Lsteal_cmp:
	beq	\t6, \zero, .Lsteal_best
	nop
	bne	\t2, \t9, .Lsteal_replace
	slt	\t0, \t3, \t8
	bne	\t0, \zero, .Lsteal_replace
	sltu	\t0, \t7, \t4
	bne	\t0, \zero, .Lsteal_replace
	nop
.Lsteal_replace:
	sb	\zero, 4(\t6)
.Lsteal_best:
	or	\t5, \v0, \zero
	or	\t6, \v1, \zero
	or	\t7, \t4, \zero
	or	\t8, \t3, \zero
	beq	\zero, \zero, .Lsteal_next
	or	\t9, \t2, \zero
.Lsteal_unlock:
	sb	\zero, 4(\v1)
.Lsteal_next:
	bne	\a1, \zero, .Lsteal_loop
	addiu	\a1, \a1, -1
	bne	\t6, \zero, .Lcommit_steal
	or	\v0, \t5, \zero
	jr	\ra
	nor	\v0, \zero, \zero
.Lcommit_steal:
	lw	\t0, 20(\t6)
	nor	\t1, \zero, \zero
	beq	\t0, \zero, .Lcommit_done
	lui	\t2, 256
	sw	\zero, 20(\t6)
	sb	\t1, 0(\t0)
.Lcommit_done:
	ori	\t2, \t2, 1
	sw	\t2, 4(\t6)
	jr	\ra
	sb	\v0, 0(\a3)
	nop
	.endm
	.globl	voice_alloc
voice_alloc:
	voice_alloc_body
