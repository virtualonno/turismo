#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	FlushCache
FlushCache:
	KERNEL_JUMP(160, 68)
