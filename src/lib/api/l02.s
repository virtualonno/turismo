#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	SysEnqIntRP
SysEnqIntRP:
	KERNEL_JUMP(192, 2)
