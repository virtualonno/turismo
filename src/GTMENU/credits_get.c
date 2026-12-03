#include "gtmenu_internal.h"

#ifndef VERSION_US
extern int g_gtmenu_player_credits;

int credits_get(void)
{
    return g_gtmenu_player_credits;
}
asm("\t.globl\tget_player_credits_us\nget_player_credits_us = credits_get\n");
#endif

#ifndef VERSION_US
extern int g_gtmenu_player_credits;

void credits_set(int credits)
{
    g_gtmenu_player_credits = credits;
}
asm("\t.globl\tset_player_credits_us\nset_player_credits_us = credits_set\n");
#endif
