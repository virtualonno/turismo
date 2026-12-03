/* Return through _crt_return with the $sp, $ra and $s0 the player state carries
   in place of those the startup saved. */
#include "gt_crt.h"
#include "gtmenu_internal.h"

extern unsigned int g_boot_saved_sp;
extern unsigned int g_boot_saved_ra;
extern unsigned int g_boot_saved_regs[];
int _crt_return();

void handoff_state_and_reboot(char *state)
{
    unsigned int *boot = (unsigned int *)state;
    unsigned int sp;
    unsigned int ra;

    sp = boot[5];
    ra = boot[6];
    g_boot_saved_sp = sp;
    g_boot_saved_ra = ra;
    crt_memcpy(g_boot_saved_regs, &boot[7], 4);
    _crt_return(0);
}
