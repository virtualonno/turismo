/* Sound's per-frame callback: steps the voices, then the sequencer. */
#include "../gtos_internal.h"
#include "audio/audio_decls.h"

void sound_vsync(void)
{
    sound_update();
    seq_update();
}
