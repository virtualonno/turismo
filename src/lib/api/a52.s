#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	read
read:
	KERNEL_JUMP(176, 52)
