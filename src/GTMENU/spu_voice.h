#ifndef GTMENU_SPU_VOICE_H
#define GTMENU_SPU_VOICE_H

#include <spu_voice.h>

extern struct SpuVoiceState g_gtmenu_spu_voice_state;
extern struct Voice g_gtmenu_spu_voices[24];

/* Notes use eight fractional bits per semitone. */
unsigned short spu_note_to_pitch(int note, int base);
void spu_pan_volume(struct VolPair *dst, int vol, int pan);
void gtmenu_voice_play(signed char *handle, struct VoiceDesc *desc);
void spu_silence_voices(void);

#endif
