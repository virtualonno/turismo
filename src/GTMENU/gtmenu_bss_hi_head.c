/* Leading 4-byte scalar before the 8-byte-aligned high .bss block. */
#if !defined(VERSION_US) && !defined(VERSION_EU)
static int s_gtmenu_crt_main_argc;
asm("\t.globl\tg_crt_main_argc\ng_crt_main_argc = s_gtmenu_crt_main_argc\n");
#else
static int s_gtmenu_hi_bss_lead;
#endif
