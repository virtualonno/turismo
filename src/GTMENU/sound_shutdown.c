/* Shut the sound driver down. */
#include "gtmenu_internal.h"

void gtmenu_sound_quit(void)
{
    spu_driver_quit();
}
