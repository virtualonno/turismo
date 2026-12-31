#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	EnableEvent
EnableEvent:
	KERNEL_JUMP(176, 12)
