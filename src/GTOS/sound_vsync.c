/* Sound's per-frame callback: steps the voices, then the sequencer. */
#include "gtos_internal.h"

void sound_vsync(void)
{
    gtos_voice_tick();
    seq_tick();
}
