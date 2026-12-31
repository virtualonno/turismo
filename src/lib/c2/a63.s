#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
#if SDK_RELEASE >= 420
	.word	553743184, 4339629 /* "Ps", a byte that differs by library, then five more; nothing reads them */
#elif SDK_RELEASE >= 370
	.word	201421648, 3643098 /* "Ps", a byte that differs by library, then five more; nothing reads them */
#else
	.word	167867216, 272027930 /* "Ps", a byte that differs by library, then five more; nothing reads them */
#endif
	.globl	puts
puts:
	KERNEL_JUMP(176, 63)
	nop
	nop
