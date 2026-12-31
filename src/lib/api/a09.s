#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	CloseEvent
CloseEvent:
	KERNEL_JUMP(176, 9)
