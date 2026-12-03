/* BIOS A0:06 _exit stub used by the Polyphony mini-CRT. */
	.comm	__DTOR_LIST__, 4
	.text
	.set	noreorder
	.set	noat
	.globl	_crt_exit
_crt_exit:
	addiu	$9, $0, 6
	addiu	$2, $0, 0xa0
	jr	$2
	nop
