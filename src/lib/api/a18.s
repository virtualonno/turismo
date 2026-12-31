#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	InitPAD2
InitPAD2:
	KERNEL_JUMP(176, 18)
