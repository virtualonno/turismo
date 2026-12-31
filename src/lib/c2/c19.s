#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	setjmp
setjmp:
	KERNEL_JUMP(160, 19)
