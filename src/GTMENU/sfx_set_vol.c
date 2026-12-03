#include "gtmenu_internal.h"

static void sfx_set_volume(int volume)
{
    *(short *)&se_volume = volume;
}
