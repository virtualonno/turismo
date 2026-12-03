/* Display blanking: turns the display off after the next vertical blank and clears VRAM. */
#include <sys/types.h>
#include <libetc.h>
#include "gtos_internal.h"


void display_blank_and_clear(void)
{
    VSync(0);
    disp_set_mask(0);
    vram_clear_screen();
}
