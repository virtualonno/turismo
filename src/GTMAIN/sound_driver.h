#ifndef GTMAIN_SOUND_DRIVER_H
#define GTMAIN_SOUND_DRIVER_H

#include <spu_voice.h>

/* Engine audio bank header, channel handle, and per-bank sound state (0x28 B). */
struct EngineInitBankEntry {
    int count;
    void *ptr;
};

struct EngineInitBank {
    int header_words[6];
    struct EngineInitBankEntry entries[1];
};

struct EngineInitChannel {
    signed char handle;         /* +0x00 (reverb targets +0x10 and +0x1c in state) */
    signed char index;
    signed char current_index;
    unsigned char tail_padding[9];
};

struct EngineInitState {
    void *ptr;
    unsigned char count;
    unsigned char prio;
    short base_scale;
    short rpm;
    short gain;
    short vol_l;
    short vol_r;
    struct EngineInitChannel ch[2];
};

void sound_quit(void);
void spu_set_reverb_enabled(int on);
void spu_set_reverb_volume(int left, int right);
void spu_upload_samples(int spu_addr, unsigned char *data, unsigned long size);
/* Notes carry eight fractional bits per semitone; 3072 is one octave. */
unsigned short voice_note_to_pitch(int note, int base);
void voice_pan_volume(struct VolPair *dst, int vol, int pan);
void voice_play(signed char *handle, struct VoiceDesc *param);
void voice_set_reverb(signed char *handle, unsigned char rev);
void voice_set_volume(signed char *handle, struct VolPair *vol);

#endif
