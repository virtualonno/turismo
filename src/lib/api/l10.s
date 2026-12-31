#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	ChangeClearRCnt
ChangeClearRCnt:
	KERNEL_JUMP(192, 10)
