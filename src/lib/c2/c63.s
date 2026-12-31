#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	printf
printf:
	KERNEL_JUMP(160, 63)
