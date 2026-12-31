; LIBCARD A79
	opt	c+,at-,m-
	include	"hw/kernel.inc"

	xdef	_card_read

	section	.text

_card_read:
	bios	$b0,$4f
