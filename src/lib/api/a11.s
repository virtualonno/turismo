#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	TestEvent
TestEvent:
	KERNEL_JUMP(176, 11)
