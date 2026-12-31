#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	InitCARD2
InitCARD2:
	KERNEL_JUMP(176, 74)
