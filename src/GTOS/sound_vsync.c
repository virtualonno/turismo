/* Sound's per-frame callback: steps the voices, then the sequencer. */
#include "gtos_internal.h"
#include "sound_vsync.h"

void sound_vsync(void)
{
    sound_update();
    seq_update();
}
