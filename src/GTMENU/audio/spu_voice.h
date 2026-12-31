#ifndef GTMENU_SPU_VOICE_H
#define GTMENU_SPU_VOICE_H

#include <audio/spu_voice.h>

extern struct SpuVoiceState g_sound_voice_state;
extern struct Voice g_sound_voices[24];

/* Notes use eight fractional bits per semitone. */
unsigned short voice_note_to_pitch(int note, int base);
void voice_pan_volume(struct VolPair *dst, int vol, int pan);
void voice_play(signed char *handle, struct VoiceDesc *desc);
void voice_stop_all(void);

#endif
