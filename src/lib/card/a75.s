#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	StartCARD2
StartCARD2:
	KERNEL_JUMP(176, 75)
