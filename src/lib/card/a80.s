#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	_new_card
_new_card:
	KERNEL_JUMP(176, 80)
