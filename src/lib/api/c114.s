#include <asm.h>
#include <hw/kernel_call.h>

	.set	noreorder
	.text
#if SDK_RELEASE >= 420
	.word	553677648, 4339373 /* "Ps", a byte that differs by library, then five more; nothing reads them */
#elif SDK_RELEASE >= 410
	.word	436237136, 272738826 /* "Ps", a byte that differs by library, then five more; nothing reads them */
#else
	.word	167801680, 3553355 /* "Ps", a byte that differs by library, then five more; nothing reads them */
#endif
	.globl	_96_remove
_96_remove:
	KERNEL_JUMP(160, 114)
	nop
	nop
