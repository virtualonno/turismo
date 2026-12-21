/*
 * draw_object_light_flares(void *ctx, void *flares, int count)
 *
 * Projects each course-object light flare with GTE (applying per-object scale
 * shift) and splices a 13-packet (392 B) additive 6-sided flare into the OT:
 * DR_TPAGE 0xE1000220 (DFE=1, ABR=1 B+F additive), 6 POLY_G4 inner-to-outer
 * sector quads (opcode 0x3b, 36 B each), and 6 POLY_G3 outer-ring triangles
 * (opcode 0x33, 28 B each).
 *
 * Uses numeric GPRs ($0-$31) and numeric COP2 registers ($0-$31);
 * COP2 $0 (VXY0 / RT11_RT12) is distinct from GPR $0 (zero).
 *
 *   In:        $4 (a0) = render context (shift at +40, scaleShift at +42,
 *                        localEye at +56..+60, saved GTE state and 2D flare
 *                        scratch at +184..+299, object scale shift at +864,
 *                        OT base at +924, prim_ptr at +928);
 *              $5 (a1) = pointer to array of 20-byte object light-flare
 *                        descriptors;
 *              $6 (a2) = number of light flares to render
 *   Out:       $2 (v0) = flares + count * 20 (unchanged $a1 on count == 0
 *                        exit, which skips GTE save/restore and the prim_ptr
 *                        store); updates ctx->prim_ptr (+928) and links
 *                        emitted flare chains into OT
 *   Clobbers:  $2-$15, $24-$25, hi/lo; ctx scratch (+184..+299);
 *              when count != 0: COP2 data V0-V2/RGBC/IR0-IR3/SXY0-SXY2/
 *              SZ0-SZ3/RGB0-RGB2/MAC0-MAC3 and ctrl LCM rows 0 & 2 ($16-$17,
 *              $19-$20), DQA ($27, left at 2048), DQB ($28, left at 0),
 *              FLAG ($31)
 *   Preserves: $1, $16-$23, $28-$31; COP2 ctrl RT ($0-$4), TR ($5-$7),
 *              LLM/BK ($8-$15), LCM LG2/LG3 ($18), FC ($21-$23),
 *              OFX/OFY/H ($24-$26), ZSF3/ZSF4 ($29-$30) (all COP2 regs if
 *              count == 0)
 */
	.set	noreorder
	.set	noat
	.text

/* GTE COP2 command encodings (c2 <imm25>). */
	.equ	GTE_RTPS,		0x180001	/* cmd=0x01 sf=1 lm=0: single-vertex perspective */
	.equ	GTE_DPCS,		0x780010	/* cmd=0x10 sf=1 lm=0: single-color depth cue */
	.equ	GTE_MVMVA_LCM_V1_SF1,	0x4ce012	/* cmd=0x12 sf=1 mx=LCM v=V1 cv=NONE: flare/camera dot products */
	.equ	GTE_RTPT,		0x280030	/* cmd=0x30 sf=1 lm=0: triple-vertex perspective */
	.equ	GTE_GPF12,		0x198003d	/* cmd=0x3d sf=1 lm=0: general-purpose interpolation (sf=1) */

	.globl	draw_object_light_flares
draw_object_light_flares:
	addiu	$29, $29, -16
	addu	$14, $4, $0
	sw	$16, 0($29)
	addu	$16, $6, $0
	sw	$19, 12($29)
	sw	$18, 8($29)
	beq	$16, $0, .Ldone
	sw	$17, 4($29)
	addu	$10, $14, $0
	/* Clear 2D flare scratch matrix (+188..+204) and save GTE control state:
	 * H ($26), OFX/OFY ($24-$25), translation TR ($5-$7), and rotation R11..R33 ($0-$4). */
	sw	$0, 188($14)
	sw	$0, 192($14)
	sw	$0, 196($14)
	sw	$0, 200($14)
	sw	$0, 204($14)
	cfc2	$2, $26
	nop
	sw	$2, 208($14)
	cfc2	$2, $24
	cfc2	$3, $25
	sw	$2, 212($14)
	sw	$3, 216($14)
	cfc2	$3, $5
	cfc2	$2, $6
	sw	$3, 220($14)
	cfc2	$3, $7
	sw	$2, 224($14)
	sw	$3, 228($14)
	cfc2	$2, $0
	cfc2	$3, $1
	sw	$2, 232($14)
	cfc2	$2, $2
	sw	$3, 236($14)
	cfc2	$3, $3
	sw	$2, 240($14)
	cfc2	$2, $4
	nop
	sw	$2, 248($14)
	/* Load GTE color-matrix row 2 ($19-$20) from ctx+56..+60 and set DQA ($27)=2048, DQB ($28)=0. */
	lw	$2, 56($14)
	sw	$3, 244($14)
	lw	$3, 60($14)
	ctc2	$2, $19
	ctc2	$3, $20
	addiu	$19, $0, 2048
	ctc2	$19, $27
	addu	$19, $0, $0
	ctc2	$19, $28
	lw	$8, 928($14)
	beq	$16, $0, .Lstore_prim_ptr
	nop
	lui	$18, 0xff
	ori	$18, $18, 0xffff
.Lflare_loop:
	lw	$3, 0($5)
	lw	$12, 4($5)
	mtc2	$3, $0
	mtc2	$12, $1
	lhu	$25, 42($14)
	addi	$16, $16, -1
	nop
	nop
	c2	GTE_RTPS
	lw	$6, 16($5)
	lwc2	$2, 8($5)
	lwc2	$3, 12($5)
	lui	$2, 0x3300
	or	$24, $6, $2
	cfc2	$4, $31
	swc2	$14, 184($10)
	mfc2	$13, $8
	mfc2	$7, $9
	mfc2	$11, $10
	mfc2	$9, $11
	ctc2	$3, $16
	ctc2	$12, $17
	lw	$17, 924($14)
	srl	$12, $12, 0x10
	nop
	nop
	c2	GTE_MVMVA_LCM_V1_SF1
	lhu	$2, 40($14)
	bltz	$4, .Lnext_flare
	sllv	$15, $9, $2
	bgez	$7, .Labs_x_done
	sra	$15, $15, 0xd
	subu	$7, $0, $7
.Labs_x_done:
	addu	$4, $11, $0
	bgez	$4, .Labs_y_done
	addu	$3, $9, $0
	subu	$4, $0, $4
.Labs_y_done:
	bgez	$3, .Labs_z_done
	slt	$2, $7, $4
	subu	$3, $0, $3
.Labs_z_done:
	beq	$2, $0, .Lsort_xy_done
	addu	$2, $7, $0
	addu	$7, $4, $0
	addu	$4, $2, $0
.Lsort_xy_done:
	slt	$2, $7, $3
	beq	$2, $0, .Lsort_xz_done
	addu	$2, $7, $0
	addu	$7, $3, $0
	addu	$3, $2, $0
.Lsort_xz_done:
	slt	$2, $4, $3
	beq	$2, $0, .Lsort_yz_done
	addu	$2, $4, $0
	addu	$4, $3, $0
	addu	$3, $2, $0
.Lsort_yz_done:
	sra	$2, $4, 0x1
	addu	$2, $7, $2
	sra	$3, $3, 0x2
	addu	$7, $2, $3
	addiu	$2, $0, 2048
	mfc2	$4, $25
	mfc2	$3, $27
	mtc2	$2, $8
	mtc2	$24, $6
	addiu	$19, $0, 2
	srav	$2, $7, $19
	add	$7, $7, $2
	nop
	nop
	c2	GTE_DPCS
	srav	$3, $3, $25
	subu	$3, $3, $4
	sra	$2, $3, 0x2
	addu	$3, $3, $2
	blez	$3, .Lnext_flare
	nop
	lhu	$2, 864($14)
	nop
	bgez	$2, .Lshift_left_scale
	nop
	subu	$2, $0, $2
	srav	$12, $12, $2
	j	.Lshift_scale_done
	srav	$13, $13, $2
.Lshift_left_scale:
	sllv	$12, $12, $2
	sllv	$13, $13, $2
.Lshift_scale_done:
	addiu	$2, $0, 32767
	slt	$2, $2, $7
	beq	$2, $0, .Lscale_done
	addiu	$4, $0, 32767
.Lscale_down_loop:
	sra	$7, $7, 0x1
	slt	$2, $4, $7
	bne	$2, $0, .Lscale_down_loop
	sra	$3, $3, 0x1
.Lscale_done:
	addu	$25, $8, $0
	addiu	$9, $8, 8
	addiu	$11, $8, 224
	mfc2	$2, $22
	nop
	sw	$2, 228($8)
	sw	$2, 256($8)
	sw	$2, 284($8)
	sw	$2, 312($8)
	sw	$2, 340($8)
	sw	$2, 368($8)
	swc2	$14, 16($8)
	swc2	$14, 52($8)
	swc2	$14, 88($8)
	swc2	$14, 124($8)
	swc2	$14, 160($8)
	swc2	$14, 196($8)
	mtc2	$13, $8
	mtc2	$12, $9
	sll	$2, $3, 0xc
	div	$0, $2, $7
	nop
	nop
	c2	GTE_GPF12
	lui	$4, 0xe100
	ori	$4, $4, 0x220
	and	$3, $9, $18
	lui	$2, 0x800
	or	$7, $3, $2
	lui	$2, 0x100
	or	$3, $3, $2
	sw	$3, 0($8)
	sw	$4, 4($8)
	addi	$2, $7, 36
	sw	$2, 8($8)
	addi	$2, $2, 36
	sw	$2, 44($8)
	addi	$2, $2, 36
	sw	$2, 80($8)
	addi	$2, $2, 36
	sw	$2, 116($8)
	addi	$2, $2, 36
	sw	$2, 152($8)
	addi	$2, $2, 36
	and	$7, $11, $18
	lui	$3, 0x600
	or	$7, $7, $3
	sw	$2, 188($8)
	addi	$2, $7, 28
	sw	$2, 224($8)
	addi	$2, $2, 28
	sw	$2, 252($8)
	addi	$2, $2, 28
	sw	$2, 280($8)
	addi	$2, $2, 28
	sw	$2, 308($8)
	addi	$2, $2, 28
	sw	$2, 336($8)
	addi	$2, $2, 28
	sw	$2, 364($8)
	lui	$2, 0x3b00
	or	$2, $6, $2
	sw	$2, 12($8)
	sw	$2, 48($8)
	sw	$2, 84($8)
	sw	$2, 120($8)
	sw	$2, 156($8)
	sw	$2, 192($8)
	mflo	$3
	mfc2	$12, $9
	addiu	$13, $3, 4096
	sra	$13, $13, 0x1
	mult	$12, $13
	sll	$2, $3, 0x1
	lui	$7, %hi(k_cos_from_sin_q12_table)
	addu	$7, $7, $2
	lh	$7, %lo(k_cos_from_sin_q12_table)($7)
	mflo	$12
	lw	$8, 208($10)
	sra	$12, $12, 0xc
	addiu	$19, $0, 3547
	mult	$12, $19
	addu	$4, $15, $0
	slti	$2, $4, 4096
	bne	$2, $0, .Lot_index_clamped
	subu	$2, $0, $7
	addiu	$4, $0, 4095
.Lot_index_clamped:
	sh	$2, 190($10)
	sll	$2, $4, 0x2
	addu	$24, $17, $2
	sh	$3, 188($10)
	sh	$7, 194($10)
	sh	$3, 196($10)
	mflo	$7
	lh	$13, 184($10)
	lh	$15, 186($10)
	sra	$7, $7, 0xc
	sra	$4, $12, 0x1
	subu	$2, $0, $12
	sh	$12, 254($10)
	sra	$12, $12, 0x7
	subu	$3, $0, $4
	sh	$2, 266($10)
	subu	$2, $0, $7
	sh	$0, 252($10)
	sh	$7, 256($10)
	sh	$4, 258($10)
	sh	$7, 260($10)
	sh	$3, 262($10)
	sh	$0, 264($10)
	sh	$2, 268($10)
	sh	$3, 270($10)
	sh	$2, 272($10)
	bne	$12, $0, .Linner_x_nonzero
	sh	$4, 274($10)
	addiu	$12, $0, 1
.Linner_x_nonzero:
	sra	$7, $7, 0x7
	bne	$7, $0, .Linner_y_nonzero
	sra	$2, $12, 0x1
	addiu	$7, $0, 1
.Linner_y_nonzero:
	subu	$3, $0, $2
	sh	$2, 280($10)
	sh	$2, 288($10)
	subu	$2, $0, $7
	sh	$2, 290($10)
	sh	$2, 294($10)
	subu	$2, $0, $12
	addiu	$19, $0, 1638
	sh	$3, 276($10)
	sh	$7, 278($10)
	sh	$7, 282($10)
	sh	$12, 284($10)
	sh	$0, 286($10)
	sh	$3, 292($10)
	sh	$2, 296($10)
	sh	$0, 298($10)
	mtc2	$19, $8
	nop
	nop
	c2	GTE_DPCS
	/* Set up GTE for 2D screen-space flare ring projection: TR=(0,0,H), H,
	 * OFX/OFY=(sx,sy)<<16, and the 2x2 XY rotation words in $0-$2 ($3-$4 untouched). */
	addu	$19, $0, $0
	ctc2	$19, $5
	ctc2	$19, $6
	ctc2	$8, $7
	ctc2	$8, $26
	sll	$2, $13, 0x10
	ctc2	$2, $24
	sll	$2, $15, 0x10
	ctc2	$2, $25
	lw	$3, 188($10)
	lw	$2, 192($10)
	ctc2	$3, $0
	lw	$3, 196($10)
	ctc2	$2, $1
	ctc2	$3, $2
	lwc2	$0, 252($10)
	lwc2	$2, 256($10)
	lwc2	$4, 260($10)
	mtc2	$19, $1
	mtc2	$19, $3
	mtc2	$19, $5
	mfc2	$2, $22
	nop
	nop
	c2	GTE_RTPT
	sw	$2, 12($9)
	sw	$2, 48($9)
	sw	$2, 84($9)
	sw	$2, 120($9)
	sw	$2, 156($9)
	sw	$2, 192($9)
	sw	$2, 20($9)
	sw	$2, 56($9)
	sw	$2, 92($9)
	sw	$2, 128($9)
	sw	$2, 164($9)
	sw	$2, 200($9)
	mfc2	$2, $12
	mfc2	$3, $13
	mfc2	$4, $14
	lwc2	$0, 264($10)
	lwc2	$2, 268($10)
	lwc2	$4, 272($10)
	nop
	nop
	c2	GTE_RTPT
	sw	$2, 32($9)
	sw	$3, 68($9)
	sw	$4, 104($9)
	sw	$2, 16($11)
	sw	$3, 44($11)
	sw	$4, 72($11)
	sw	$2, 164($11)
	sw	$3, 24($11)
	sw	$4, 52($11)
	sw	$0, 28($9)
	sw	$0, 64($9)
	sw	$0, 100($9)
	sw	$0, 136($9)
	sw	$0, 172($9)
	sw	$0, 208($9)
	mfc2	$2, $12
	mfc2	$3, $13
	mfc2	$4, $14
	lwc2	$0, 276($10)
	lwc2	$2, 280($10)
	lwc2	$4, 284($10)
	nop
	nop
	c2	GTE_RTPT
	sw	$2, 140($9)
	sw	$3, 176($9)
	sw	$4, 212($9)
	sw	$2, 100($11)
	sw	$3, 128($11)
	sw	$4, 156($11)
	sw	$2, 80($11)
	sw	$3, 108($11)
	sw	$4, 136($11)
	sw	$0, 12($11)
	sw	$0, 40($11)
	sw	$0, 68($11)
	sw	$0, 96($11)
	sw	$0, 124($11)
	sw	$0, 152($11)
	mfc2	$2, $12
	mfc2	$3, $13
	mfc2	$4, $14
	lwc2	$0, 288($10)
	lwc2	$2, 292($10)
	lwc2	$4, 296($10)
	nop
	nop
	c2	GTE_RTPT
	sw	$2, 196($9)
	sw	$3, 16($9)
	sw	$4, 52($9)
	sw	$2, 24($9)
	sw	$3, 60($9)
	sw	$4, 96($9)
	sw	$2, 148($11)
	sw	$3, 8($11)
	sw	$4, 36($11)
	sw	$0, 20($11)
	sw	$0, 48($11)
	sw	$0, 76($11)
	sw	$0, 104($11)
	sw	$0, 132($11)
	sw	$0, 160($11)
	mfc2	$2, $12
	mfc2	$3, $13
	mfc2	$4, $14
	sw	$2, 88($9)
	sw	$3, 124($9)
	sw	$4, 160($9)
	sw	$2, 132($9)
	sw	$3, 168($9)
	sw	$4, 204($9)
	sw	$2, 64($11)
	sll	$2, $25, 0x8
	sw	$3, 92($11)
	sw	$4, 120($11)
	lwl	$3, 2($24)
	swl	$2, 2($24)
	swl	$3, 142($11)
	addiu	$8, $11, 168
	/* Restore GTE DQA ($27=2048), H ($26), OFX/OFY ($24-$25), TR ($5-$7),
	 * and the overwritten rotation words R11..R23 ($0-$2; $3-$4 were not modified). */
	addiu	$19, $0, 2048
	ctc2	$19, $27
	lw	$19, 208($10)
	nop
	ctc2	$19, $26
	lw	$2, 216($10)
	lw	$19, 212($10)
	nop
	ctc2	$19, $24
	ctc2	$2, $25
	lw	$3, 220($10)
	lw	$2, 224($10)
	ctc2	$3, $5
	lw	$3, 228($10)
	ctc2	$2, $6
	ctc2	$3, $7
	lw	$3, 232($10)
	lw	$2, 236($10)
	ctc2	$3, $0
	lw	$3, 240($10)
	ctc2	$2, $1
	ctc2	$3, $2
.Lnext_flare:
	bne	$16, $0, .Lflare_loop
	addiu	$5, $5, 20
.Lstore_prim_ptr:
	sw	$8, 928($14)
.Ldone:
	addu	$2, $5, $0
	lw	$19, 12($29)
	lw	$18, 8($29)
	lw	$17, 4($29)
	lw	$16, 0($29)
	jr	$31
	addiu	$29, $29, 16
