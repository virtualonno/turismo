#include "sound_entry_def.h"

void sfx_play_entry();

void sfx_play_stereo(SoundEntry *entry, int stereo)
{
    if (stereo == 0) {
        sfx_play_entry(entry, 0x4000, 0x40, 0);
    } else {
        sfx_play_entry(entry, 0x4000, 0, 0);
        sfx_play_entry(entry + 1, 0x4000, 0x7f, 0);
    }
}
