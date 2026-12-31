#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	StopCARD2
StopCARD2:
	KERNEL_JUMP(176, 76)
