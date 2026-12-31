#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	ReturnFromException
ReturnFromException:
	KERNEL_JUMP(176, 23)
