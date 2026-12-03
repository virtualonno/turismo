#include "gtmain_internal.h"

void main(void)
{
    gtmain_run_main();
}

void gtmain_audio_tick(void)
{
    sound_update();
    seq_update();
}
