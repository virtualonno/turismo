#include "gtmenu_internal.h"

static void bgm_set_volume(int volume)
{
    *(short *)&bgm_volume = volume;
}
