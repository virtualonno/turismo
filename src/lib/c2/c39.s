; LIBC C39
	opt	c+,at-,m-
	include	"hw/kernel.inc"

	xdef	bcopy

	section	.text

bcopy:
	bios	$a0,$27
