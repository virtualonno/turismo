; LIBC C38
	opt	c+,at-,m-
	include	"hw/kernel.inc"

	xdef	tolower

	section	.text

tolower:
	bios	$a0,$26
