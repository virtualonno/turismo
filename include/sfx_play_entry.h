#ifndef SFX_PLAY_ENTRY_H
#define SFX_PLAY_ENTRY_H

#include "sound_entry_def.h"

extern void sfx_play_entry(SoundEntry *entry, int vol, int pan, int prio);
extern void sfx_play_stereo(SoundEntry *entry, int stereo);

#endif
