#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	close
close:
	KERNEL_JUMP(176, 54)
