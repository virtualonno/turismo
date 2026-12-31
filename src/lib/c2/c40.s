; LIBC C40
	opt	c+,at-,m-
	include	"hw/kernel.inc"

	xdef	bzero

	section	.text

bzero:
	bios	$a0,$28
