#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	OpenEvent
OpenEvent:
	KERNEL_JUMP(176, 8)
