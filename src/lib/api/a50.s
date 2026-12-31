#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	open
open:
	KERNEL_JUMP(176, 50)
