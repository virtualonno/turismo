/*
 * draw_object_light_flares(void *ctx, void *flares, int count)
 *
 * Projects each course-object light flare with GTE (applying per-object scale
 * shift) and splices a 13-packet (392 B) additive 6-sided flare into the OT:
 * DR_TPAGE 3774874144 (DFE=1, ABR=1 B+F additive), 6 POLY_G4 inner-to-outer
 * sector quads (opcode 59, 36 B each), and 6 POLY_G3 outer-ring triangles
 * (opcode 51, 28 B each).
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
	.equ	GTE_RTPS,		1572865	/* cmd=1 sf=1 lm=0: single-vertex perspective */
	.equ	GTE_DPCS,		7864336	/* cmd=16 sf=1 lm=0: single-color depth cue */
	.equ	GTE_MVMVA_LCM_V1_SF1,	5038098	/* cmd=18 sf=1 mx=LCM v=V1 cv=NONE: flare/camera dot products */
	.equ	GTE_RTPT,		2621488	/* cmd=48 sf=1 lm=0: triple-vertex perspective */
	.equ	GTE_GPF12,		26738749	/* cmd=61 sf=1 lm=0: general-purpose interpolation (sf=1) */
	.macro	draw_object_light_flares_body zero=$0,at=$1,v0=$2,v1=$3,a0=$4,a1=$5,a2=$6,a3=$7,t0=$8,t1=$9,t2=$10,t3=$11,t4=$12,t5=$13,t6=$14,t7=$15,s0=$16,s1=$17,s2=$18,s3=$19,s4=$20,s5=$21,s6=$22,s7=$23,t8=$24,t9=$25,k0=$26,k1=$27,gp=$28,sp=$29,fp=$30,ra=$31,gte_vxy0=$0,gte_vz0=$1,gte_vxy1=$2,gte_vz1=$3,gte_vxy2=$4,gte_vz2=$5,gte_rgbc=$6,gte_otz=$7,gte_ir0=$8,gte_ir1=$9,gte_ir2=$10,gte_ir3=$11,gte_sxy0=$12,gte_sxy1=$13,gte_sxy2=$14,gte_sxyp=$15,gte_sz0=$16,gte_sz1=$17,gte_sz2=$18,gte_sz3=$19,gte_rgb0=$20,gte_rgb1=$21,gte_rgb2=$22,gte_res1=$23,gte_mac0=$24,gte_mac1=$25,gte_mac2=$26,gte_mac3=$27,gte_irgb=$28,gte_orgb=$29,gte_lzcs=$30,gte_lzcr=$31,gte_rt11_rt12=$0,gte_rt13_rt21=$1,gte_rt22_rt23=$2,gte_rt31_rt32=$3,gte_rt33=$4,gte_trx=$5,gte_try=$6,gte_trz=$7,gte_l11_l12=$8,gte_l13_l21=$9,gte_l22_l23=$10,gte_l31_l32=$11,gte_l33=$12,gte_rbk=$13,gte_gbk=$14,gte_bbk=$15,gte_lr1_lr2=$16,gte_lr3_lg1=$17,gte_lg2_lg3=$18,gte_lb1_lb2=$19,gte_lb3=$20,gte_rfc=$21,gte_gfc=$22,gte_bfc=$23,gte_ofx=$24,gte_ofy=$25,gte_h=$26,gte_dqa=$27,gte_dqb=$28,gte_zsf3=$29,gte_zsf4=$30,gte_flag=$31
	addiu	\sp, \sp, -16
	addu	\t6, \a0, \zero
	sw	\s0, 0(\sp)
	addu	\s0, \a2, \zero
	sw	\s3, 12(\sp)
	sw	\s2, 8(\sp)
	beq	\s0, \zero, .Ldone
	sw	\s1, 4(\sp)
	addu	\t2, \t6, \zero
	/* Clear 2D flare scratch matrix (+188..+204) and save GTE control state:
	 * H (\k0), OFX/OFY (\t8-\t9), translation TR (\a1-\a3), and rotation R11..R33 (\zero-\a0). */
	sw	\zero, 188(\t6)
	sw	\zero, 192(\t6)
	sw	\zero, 196(\t6)
	sw	\zero, 200(\t6)
	sw	\zero, 204(\t6)
	cfc2	\v0, \gte_h
	nop
	sw	\v0, 208(\t6)
	cfc2	\v0, \gte_ofx
	cfc2	\v1, \gte_ofy
	sw	\v0, 212(\t6)
	sw	\v1, 216(\t6)
	cfc2	\v1, \gte_trx
	cfc2	\v0, \gte_try
	sw	\v1, 220(\t6)
	cfc2	\v1, \gte_trz
	sw	\v0, 224(\t6)
	sw	\v1, 228(\t6)
	cfc2	\v0, \gte_rt11_rt12
	cfc2	\v1, \gte_rt13_rt21
	sw	\v0, 232(\t6)
	cfc2	\v0, \gte_rt22_rt23
	sw	\v1, 236(\t6)
	cfc2	\v1, \gte_rt31_rt32
	sw	\v0, 240(\t6)
	cfc2	\v0, \gte_rt33
	nop
	sw	\v0, 248(\t6)
	/* Load GTE color-matrix row 2 (\s3-\s4) from ctx+56..+60 and set DQA (\k1)=2048, DQB (\gp)=0. */
	lw	\v0, 56(\t6)
	sw	\v1, 244(\t6)
	lw	\v1, 60(\t6)
	ctc2	\v0, \gte_lb1_lb2
	ctc2	\v1, \gte_lb3
	addiu	\s3, \zero, 2048
	ctc2	\s3, \gte_dqa
	addu	\s3, \zero, \zero
	ctc2	\s3, \gte_dqb
	lw	\t0, 928(\t6)
	beq	\s0, \zero, .Lstore_prim_ptr
	nop
	lui	\s2, 255
	ori	\s2, \s2, 65535
.Lflare_loop:
	lw	\v1, 0(\a1)
	lw	\t4, 4(\a1)
	mtc2	\v1, \gte_vxy0
	mtc2	\t4, \gte_vz0
	lhu	\t9, 42(\t6)
	addi	\s0, \s0, -1
	nop
	nop
	c2	GTE_RTPS
	lw	\a2, 16(\a1)
	lwc2	\gte_vxy1, 8(\a1)
	lwc2	\gte_vz1, 12(\a1)
	lui	\v0, 13056
	or	\t8, \a2, \v0
	cfc2	\a0, \gte_flag
	swc2	\gte_sxy2, 184(\t2)
	mfc2	\t5, \gte_ir0
	mfc2	\a3, \gte_ir1
	mfc2	\t3, \gte_ir2
	mfc2	\t1, \gte_ir3
	ctc2	\v1, \gte_lr1_lr2
	ctc2	\t4, \gte_lr3_lg1
	lw	\s1, 924(\t6)
	srl	\t4, \t4, 16
	nop
	nop
	c2	GTE_MVMVA_LCM_V1_SF1
	lhu	\v0, 40(\t6)
	bltz	\a0, .Lnext_flare
	sllv	\t7, \t1, \v0
	bgez	\a3, .Labs_x_done
	sra	\t7, \t7, 13
	subu	\a3, \zero, \a3
.Labs_x_done:
	addu	\a0, \t3, \zero
	bgez	\a0, .Labs_y_done
	addu	\v1, \t1, \zero
	subu	\a0, \zero, \a0
.Labs_y_done:
	bgez	\v1, .Labs_z_done
	slt	\v0, \a3, \a0
	subu	\v1, \zero, \v1
.Labs_z_done:
	beq	\v0, \zero, .Lsort_xy_done
	addu	\v0, \a3, \zero
	addu	\a3, \a0, \zero
	addu	\a0, \v0, \zero
.Lsort_xy_done:
	slt	\v0, \a3, \v1
	beq	\v0, \zero, .Lsort_xz_done
	addu	\v0, \a3, \zero
	addu	\a3, \v1, \zero
	addu	\v1, \v0, \zero
.Lsort_xz_done:
	slt	\v0, \a0, \v1
	beq	\v0, \zero, .Lsort_yz_done
	addu	\v0, \a0, \zero
	addu	\a0, \v1, \zero
	addu	\v1, \v0, \zero
.Lsort_yz_done:
	sra	\v0, \a0, 1
	addu	\v0, \a3, \v0
	sra	\v1, \v1, 2
	addu	\a3, \v0, \v1
	addiu	\v0, \zero, 2048
	mfc2	\a0, \gte_mac1
	mfc2	\v1, \gte_mac3
	mtc2	\v0, \gte_ir0
	mtc2	\t8, \gte_rgbc
	addiu	\s3, \zero, 2
	srav	\v0, \a3, \s3
	add	\a3, \a3, \v0
	nop
	nop
	c2	GTE_DPCS
	srav	\v1, \v1, \t9
	subu	\v1, \v1, \a0
	sra	\v0, \v1, 2
	addu	\v1, \v1, \v0
	blez	\v1, .Lnext_flare
	nop
	lhu	\v0, 864(\t6)
	nop
	bgez	\v0, .Lshift_left_scale
	nop
	subu	\v0, \zero, \v0
	srav	\t4, \t4, \v0
	j	.Lshift_scale_done
	srav	\t5, \t5, \v0
.Lshift_left_scale:
	sllv	\t4, \t4, \v0
	sllv	\t5, \t5, \v0
.Lshift_scale_done:
	addiu	\v0, \zero, 32767
	slt	\v0, \v0, \a3
	beq	\v0, \zero, .Lscale_done
	addiu	\a0, \zero, 32767
.Lscale_down_loop:
	sra	\a3, \a3, 1
	slt	\v0, \a0, \a3
	bne	\v0, \zero, .Lscale_down_loop
	sra	\v1, \v1, 1
.Lscale_done:
	addu	\t9, \t0, \zero
	addiu	\t1, \t0, 8
	addiu	\t3, \t0, 224
	mfc2	\v0, \gte_rgb2
	nop
	sw	\v0, 228(\t0)
	sw	\v0, 256(\t0)
	sw	\v0, 284(\t0)
	sw	\v0, 312(\t0)
	sw	\v0, 340(\t0)
	sw	\v0, 368(\t0)
	swc2	\gte_sxy2, 16(\t0)
	swc2	\gte_sxy2, 52(\t0)
	swc2	\gte_sxy2, 88(\t0)
	swc2	\gte_sxy2, 124(\t0)
	swc2	\gte_sxy2, 160(\t0)
	swc2	\gte_sxy2, 196(\t0)
	mtc2	\t5, \gte_ir0
	mtc2	\t4, \gte_ir1
	sll	\v0, \v1, 12
	div	\zero, \v0, \a3
	nop
	nop
	c2	GTE_GPF12
	lui	\a0, 57600
	ori	\a0, \a0, 544
	and	\v1, \t1, \s2
	lui	\v0, 2048
	or	\a3, \v1, \v0
	lui	\v0, 256
	or	\v1, \v1, \v0
	sw	\v1, 0(\t0)
	sw	\a0, 4(\t0)
	addi	\v0, \a3, 36
	sw	\v0, 8(\t0)
	addi	\v0, \v0, 36
	sw	\v0, 44(\t0)
	addi	\v0, \v0, 36
	sw	\v0, 80(\t0)
	addi	\v0, \v0, 36
	sw	\v0, 116(\t0)
	addi	\v0, \v0, 36
	sw	\v0, 152(\t0)
	addi	\v0, \v0, 36
	and	\a3, \t3, \s2
	lui	\v1, 1536
	or	\a3, \a3, \v1
	sw	\v0, 188(\t0)
	addi	\v0, \a3, 28
	sw	\v0, 224(\t0)
	addi	\v0, \v0, 28
	sw	\v0, 252(\t0)
	addi	\v0, \v0, 28
	sw	\v0, 280(\t0)
	addi	\v0, \v0, 28
	sw	\v0, 308(\t0)
	addi	\v0, \v0, 28
	sw	\v0, 336(\t0)
	addi	\v0, \v0, 28
	sw	\v0, 364(\t0)
	lui	\v0, 15104
	or	\v0, \a2, \v0
	sw	\v0, 12(\t0)
	sw	\v0, 48(\t0)
	sw	\v0, 84(\t0)
	sw	\v0, 120(\t0)
	sw	\v0, 156(\t0)
	sw	\v0, 192(\t0)
	mflo	\v1
	mfc2	\t4, \gte_ir1
	addiu	\t5, \v1, 4096
	sra	\t5, \t5, 1
	mult	\t4, \t5
	sll	\v0, \v1, 1
	lui	\a3, %hi(k_cos_from_sin_q12_table)
	addu	\a3, \a3, \v0
	lh	\a3, %lo(k_cos_from_sin_q12_table)(\a3)
	mflo	\t4
	lw	\t0, 208(\t2)
	sra	\t4, \t4, 12
	addiu	\s3, \zero, 3547
	mult	\t4, \s3
	addu	\a0, \t7, \zero
	slti	\v0, \a0, 4096
	bne	\v0, \zero, .Lot_index_clamped
	subu	\v0, \zero, \a3
	addiu	\a0, \zero, 4095
.Lot_index_clamped:
	sh	\v0, 190(\t2)
	sll	\v0, \a0, 2
	addu	\t8, \s1, \v0
	sh	\v1, 188(\t2)
	sh	\a3, 194(\t2)
	sh	\v1, 196(\t2)
	mflo	\a3
	lh	\t5, 184(\t2)
	lh	\t7, 186(\t2)
	sra	\a3, \a3, 12
	sra	\a0, \t4, 1
	subu	\v0, \zero, \t4
	sh	\t4, 254(\t2)
	sra	\t4, \t4, 7
	subu	\v1, \zero, \a0
	sh	\v0, 266(\t2)
	subu	\v0, \zero, \a3
	sh	\zero, 252(\t2)
	sh	\a3, 256(\t2)
	sh	\a0, 258(\t2)
	sh	\a3, 260(\t2)
	sh	\v1, 262(\t2)
	sh	\zero, 264(\t2)
	sh	\v0, 268(\t2)
	sh	\v1, 270(\t2)
	sh	\v0, 272(\t2)
	bne	\t4, \zero, .Linner_x_nonzero
	sh	\a0, 274(\t2)
	addiu	\t4, \zero, 1
.Linner_x_nonzero:
	sra	\a3, \a3, 7
	bne	\a3, \zero, .Linner_y_nonzero
	sra	\v0, \t4, 1
	addiu	\a3, \zero, 1
.Linner_y_nonzero:
	subu	\v1, \zero, \v0
	sh	\v0, 280(\t2)
	sh	\v0, 288(\t2)
	subu	\v0, \zero, \a3
	sh	\v0, 290(\t2)
	sh	\v0, 294(\t2)
	subu	\v0, \zero, \t4
	addiu	\s3, \zero, 1638
	sh	\v1, 276(\t2)
	sh	\a3, 278(\t2)
	sh	\a3, 282(\t2)
	sh	\t4, 284(\t2)
	sh	\zero, 286(\t2)
	sh	\v1, 292(\t2)
	sh	\v0, 296(\t2)
	sh	\zero, 298(\t2)
	mtc2	\s3, \gte_ir0
	nop
	nop
	c2	GTE_DPCS
	/* Set up GTE for 2D screen-space flare ring projection: TR=(0,0,H), H,
	 * OFX/OFY=(sx,sy)<<16, and the 2x2 XY rotation words in \zero-\v0 (\v1-\a0 untouched). */
	addu	\s3, \zero, \zero
	ctc2	\s3, \gte_trx
	ctc2	\s3, \gte_try
	ctc2	\t0, \gte_trz
	ctc2	\t0, \gte_h
	sll	\v0, \t5, 16
	ctc2	\v0, \gte_ofx
	sll	\v0, \t7, 16
	ctc2	\v0, \gte_ofy
	lw	\v1, 188(\t2)
	lw	\v0, 192(\t2)
	ctc2	\v1, \gte_rt11_rt12
	lw	\v1, 196(\t2)
	ctc2	\v0, \gte_rt13_rt21
	ctc2	\v1, \gte_rt22_rt23
	lwc2	\gte_vxy0, 252(\t2)
	lwc2	\gte_vxy1, 256(\t2)
	lwc2	\gte_vxy2, 260(\t2)
	mtc2	\s3, \gte_vz0
	mtc2	\s3, \gte_vz1
	mtc2	\s3, \gte_vz2
	mfc2	\v0, \gte_rgb2
	nop
	nop
	c2	GTE_RTPT
	sw	\v0, 12(\t1)
	sw	\v0, 48(\t1)
	sw	\v0, 84(\t1)
	sw	\v0, 120(\t1)
	sw	\v0, 156(\t1)
	sw	\v0, 192(\t1)
	sw	\v0, 20(\t1)
	sw	\v0, 56(\t1)
	sw	\v0, 92(\t1)
	sw	\v0, 128(\t1)
	sw	\v0, 164(\t1)
	sw	\v0, 200(\t1)
	mfc2	\v0, \gte_sxy0
	mfc2	\v1, \gte_sxy1
	mfc2	\a0, \gte_sxy2
	lwc2	\gte_vxy0, 264(\t2)
	lwc2	\gte_vxy1, 268(\t2)
	lwc2	\gte_vxy2, 272(\t2)
	nop
	nop
	c2	GTE_RTPT
	sw	\v0, 32(\t1)
	sw	\v1, 68(\t1)
	sw	\a0, 104(\t1)
	sw	\v0, 16(\t3)
	sw	\v1, 44(\t3)
	sw	\a0, 72(\t3)
	sw	\v0, 164(\t3)
	sw	\v1, 24(\t3)
	sw	\a0, 52(\t3)
	sw	\zero, 28(\t1)
	sw	\zero, 64(\t1)
	sw	\zero, 100(\t1)
	sw	\zero, 136(\t1)
	sw	\zero, 172(\t1)
	sw	\zero, 208(\t1)
	mfc2	\v0, \gte_sxy0
	mfc2	\v1, \gte_sxy1
	mfc2	\a0, \gte_sxy2
	lwc2	\gte_vxy0, 276(\t2)
	lwc2	\gte_vxy1, 280(\t2)
	lwc2	\gte_vxy2, 284(\t2)
	nop
	nop
	c2	GTE_RTPT
	sw	\v0, 140(\t1)
	sw	\v1, 176(\t1)
	sw	\a0, 212(\t1)
	sw	\v0, 100(\t3)
	sw	\v1, 128(\t3)
	sw	\a0, 156(\t3)
	sw	\v0, 80(\t3)
	sw	\v1, 108(\t3)
	sw	\a0, 136(\t3)
	sw	\zero, 12(\t3)
	sw	\zero, 40(\t3)
	sw	\zero, 68(\t3)
	sw	\zero, 96(\t3)
	sw	\zero, 124(\t3)
	sw	\zero, 152(\t3)
	mfc2	\v0, \gte_sxy0
	mfc2	\v1, \gte_sxy1
	mfc2	\a0, \gte_sxy2
	lwc2	\gte_vxy0, 288(\t2)
	lwc2	\gte_vxy1, 292(\t2)
	lwc2	\gte_vxy2, 296(\t2)
	nop
	nop
	c2	GTE_RTPT
	sw	\v0, 196(\t1)
	sw	\v1, 16(\t1)
	sw	\a0, 52(\t1)
	sw	\v0, 24(\t1)
	sw	\v1, 60(\t1)
	sw	\a0, 96(\t1)
	sw	\v0, 148(\t3)
	sw	\v1, 8(\t3)
	sw	\a0, 36(\t3)
	sw	\zero, 20(\t3)
	sw	\zero, 48(\t3)
	sw	\zero, 76(\t3)
	sw	\zero, 104(\t3)
	sw	\zero, 132(\t3)
	sw	\zero, 160(\t3)
	mfc2	\v0, \gte_sxy0
	mfc2	\v1, \gte_sxy1
	mfc2	\a0, \gte_sxy2
	sw	\v0, 88(\t1)
	sw	\v1, 124(\t1)
	sw	\a0, 160(\t1)
	sw	\v0, 132(\t1)
	sw	\v1, 168(\t1)
	sw	\a0, 204(\t1)
	sw	\v0, 64(\t3)
	sll	\v0, \t9, 8
	sw	\v1, 92(\t3)
	sw	\a0, 120(\t3)
	lwl	\v1, 2(\t8)
	swl	\v0, 2(\t8)
	swl	\v1, 142(\t3)
	addiu	\t0, \t3, 168
	/* Restore GTE DQA (\k1=2048), H (\k0), OFX/OFY (\t8-\t9), TR (\a1-\a3),
	 * and the overwritten rotation words R11..R23 (\zero-\v0; \v1-\a0 were not modified). */
	addiu	\s3, \zero, 2048
	ctc2	\s3, \gte_dqa
	lw	\s3, 208(\t2)
	nop
	ctc2	\s3, \gte_h
	lw	\v0, 216(\t2)
	lw	\s3, 212(\t2)
	nop
	ctc2	\s3, \gte_ofx
	ctc2	\v0, \gte_ofy
	lw	\v1, 220(\t2)
	lw	\v0, 224(\t2)
	ctc2	\v1, \gte_trx
	lw	\v1, 228(\t2)
	ctc2	\v0, \gte_try
	ctc2	\v1, \gte_trz
	lw	\v1, 232(\t2)
	lw	\v0, 236(\t2)
	ctc2	\v1, \gte_rt11_rt12
	lw	\v1, 240(\t2)
	ctc2	\v0, \gte_rt13_rt21
	ctc2	\v1, \gte_rt22_rt23
.Lnext_flare:
	bne	\s0, \zero, .Lflare_loop
	addiu	\a1, \a1, 20
.Lstore_prim_ptr:
	sw	\t0, 928(\t6)
.Ldone:
	addu	\v0, \a1, \zero
	lw	\s3, 12(\sp)
	lw	\s2, 8(\sp)
	lw	\s1, 4(\sp)
	lw	\s0, 0(\sp)
	jr	\ra
	addiu	\sp, \sp, 16
	.endm
	.globl	draw_object_light_flares
draw_object_light_flares:
	draw_object_light_flares_body
