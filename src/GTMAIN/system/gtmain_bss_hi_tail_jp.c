/* Trailing 4-byte __DTOR_LIST__ after the 8-byte-aligned JP high .bss block. */
static int s_gtmain_crt_dtor_list;
asm("\t.globl\t__DTOR_LIST__\n__DTOR_LIST__ = s_gtmain_crt_dtor_list\n");
