#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	StartPAD2
StartPAD2:
	KERNEL_JUMP(176, 19)
