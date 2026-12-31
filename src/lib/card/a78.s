#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	_card_write
_card_write:
	KERNEL_JUMP(176, 78)
