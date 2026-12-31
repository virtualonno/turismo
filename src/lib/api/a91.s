#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	ChangeClearPAD
ChangeClearPAD:
	KERNEL_JUMP(176, 91)
