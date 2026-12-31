; LIBAPI A51
	opt	c+,at-,m-
	include	"hw/kernel.inc"

	xdef	lseek

	section	.text

lseek:
	bios	$b0,$33
