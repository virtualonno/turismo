#include "gtmain_internal.h"

void gtmain_audio_tick(void)
{
    sound_update();
    seq_update();
}
