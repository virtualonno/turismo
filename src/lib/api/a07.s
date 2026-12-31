#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	DeliverEvent
DeliverEvent:
	KERNEL_JUMP(176, 7)
