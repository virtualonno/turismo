#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	StopPAD2
StopPAD2:
	KERNEL_JUMP(176, 20)
