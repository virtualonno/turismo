#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	SysDeqIntRP
SysDeqIntRP:
	KERNEL_JUMP(192, 3)
