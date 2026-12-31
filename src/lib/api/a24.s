#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	ResetEntryInt
ResetEntryInt:
	KERNEL_JUMP(176, 24)
