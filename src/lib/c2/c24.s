; LIBC C24
	opt	c+,at-,m-
	include	"hw/kernel.inc"

	xdef	strncmp

	section	.text

strncmp:
	bios	$a0,$18
