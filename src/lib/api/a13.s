#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	DisableEvent
DisableEvent:
	KERNEL_JUMP(176, 13)
