/* Program entry (_start) and exit return (_crt_return) for the Polyphony mini-CRT.
   Saves caller $s0-$s7, $sp, and $ra, switches to g_crt_stack_top if nonzero, and
   jumps to _crt_start; _crt_return restores caller registers and returns $a0. */

	.data
	.align	2
	.globl	g_boot_saved_sp
g_boot_saved_sp:
	.space	4
	.globl	g_boot_saved_ra
g_boot_saved_ra:
	.space	4
	.globl	g_boot_saved_regs
g_boot_saved_regs:
	.space	32

	.text
	.align	2
	.macro	_start_body zero=$0,at=$1,v0=$2,v1=$3,a0=$4,a1=$5,a2=$6,a3=$7,t0=$8,t1=$9,t2=$10,t3=$11,t4=$12,t5=$13,t6=$14,t7=$15,s0=$16,s1=$17,s2=$18,s3=$19,s4=$20,s5=$21,s6=$22,s7=$23,t8=$24,t9=$25,k0=$26,k1=$27,gp=$28,sp=$29,fp=$30,ra=$31
	la	\v0, g_boot_saved_regs
	sw	\s0, 0(\v0)
	sw	\s1, 4(\v0)
	sw	\s2, 8(\v0)
	sw	\s3, 12(\v0)
	sw	\s4, 16(\v0)
	sw	\s5, 20(\v0)
	sw	\s6, 24(\v0)
	sw	\s7, 28(\v0)
	lw	\v0, g_crt_stack_top
	sw	\sp, g_boot_saved_sp
	beq	\v0, \zero, .Lkeep_stack
	move	\sp, \v0
.Lkeep_stack:
	sw	\ra, g_boot_saved_ra
	j	_crt_start
	.endm
	.globl	_start
_start:
	_start_body

	.macro	_crt_return_body zero=$0,at=$1,v0=$2,v1=$3,a0=$4,a1=$5,a2=$6,a3=$7,t0=$8,t1=$9,t2=$10,t3=$11,t4=$12,t5=$13,t6=$14,t7=$15,s0=$16,s1=$17,s2=$18,s3=$19,s4=$20,s5=$21,s6=$22,s7=$23,t8=$24,t9=$25,k0=$26,k1=$27,gp=$28,sp=$29,fp=$30,ra=$31
	lw	\ra, g_boot_saved_ra
	lw	\sp, g_boot_saved_sp
	la	\v0, g_boot_saved_regs
	lw	\s0, 0(\v0)
	lw	\s1, 4(\v0)
	lw	\s2, 8(\v0)
	lw	\s3, 12(\v0)
	lw	\s4, 16(\v0)
	lw	\s5, 20(\v0)
	lw	\s6, 24(\v0)
	lw	\s7, 28(\v0)
	move	\v0, \a0
	j	\ra
	.endm
	.globl	_crt_return
_crt_return:
	_crt_return_body
