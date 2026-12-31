#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	HookEntryInt
HookEntryInt:
	KERNEL_JUMP(176, 25)
