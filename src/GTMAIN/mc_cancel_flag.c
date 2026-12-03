#include "gtmain_internal.h"

asm("\t.extern\tg_gtmain_mc_choice_allow_cancel, 1\n");

void mc_disable_cancel(void)
{
    g_gtmain_mc_choice_allow_cancel = 0;
}

void mc_enable_cancel(void)
{
    g_gtmain_mc_choice_allow_cancel = 1;
}
