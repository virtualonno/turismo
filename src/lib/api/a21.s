#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	PAD_init2
PAD_init2:
	KERNEL_JUMP(176, 21)
