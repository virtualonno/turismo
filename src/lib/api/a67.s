#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	nextfile
nextfile:
	KERNEL_JUMP(176, 67)
