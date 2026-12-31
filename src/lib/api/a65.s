#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	format
format:
	KERNEL_JUMP(176, 65)
