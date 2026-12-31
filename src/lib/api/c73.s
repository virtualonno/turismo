#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	GPU_cw
GPU_cw:
	KERNEL_JUMP(160, 73)
