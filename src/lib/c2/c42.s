#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	memcpy
memcpy:
	KERNEL_JUMP(160, 42)
