#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
	.globl	EnterCriticalSection
EnterCriticalSection:
	SYSCALL(1)
