#include <sys/types.h>
#include <libetc.h>
#include "gt_crt.h"
#include "gtmenu_internal.h"
/* Removes the vertical-blank callback. */

static void gtmenu_sound_stop_vsync(void)
{
    VSyncCallback(0);
}

/* Zero the instrument bank and the BGM sequence before the sound driver starts. */


void gtmenu_sound_clear(void)
{
    inst_bank = 0;
    crt_memset((int)inst_bank_buf, 0, 0x2800);
    crt_memset((int)bgm_seq, 0, 0x2a8);
}
