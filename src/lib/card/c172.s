#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	_card_load
_card_load:
	KERNEL_JUMP(160, 172)
