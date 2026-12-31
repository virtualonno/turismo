#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	strcmp
strcmp:
	KERNEL_JUMP(160, 23)
