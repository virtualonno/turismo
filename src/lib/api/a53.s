#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	write
write:
	KERNEL_JUMP(176, 53)
