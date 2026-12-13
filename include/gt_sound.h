#ifndef GT_SOUND_H
#define GT_SOUND_H

#include "spu_voice.h"
#include "sequencer.h"

#ifndef SPU_REG_BASE
#define SPU_REG_BASE            0x1f801c00
#endif
#ifndef SPU_REVERB_REG_BASE
#define SPU_REVERB_REG_BASE     0x1f801dc0
#endif

/* Engine audio bank header, per-sample zone entry, voice channel, and state (0x28 B). */
struct EngineSampleEntry {
    short div;
    short min;
    short max;
    short vol;
    unsigned int mul;
    unsigned int spu_addr;
};

struct EngineBankGroup {
    unsigned int count;
    struct EngineSampleEntry *samples;
};

struct EngineSampleBank {
    unsigned int magic;
    unsigned int base;
    unsigned int header_size;
    unsigned int spu_base;
    unsigned int sample_data_size;
    unsigned int sample_data_addr;
    struct EngineBankGroup groups[2];
};

struct EngineSoundChannel {
    signed char handle;         /* +0x00 (reverb targets +0x10 and +0x1c in state) */
    signed char idx;
    signed char cur_idx;
    char reserved;
    short vol_l;
    short vol_r;
    unsigned short pitch;
    unsigned short ssa;
};

struct EngineSoundState {
    struct EngineSampleEntry *eng;
    unsigned char count;
    unsigned char prio;
    short base_scale;
    unsigned short rpm;
    short gain;
    short vol_l;
    short vol_r;
    struct EngineSoundChannel ch[2];
};

/* Shared sound driver and sequencer state (per-executable BSS/data). */
extern int g_sound_initialized;
extern int g_sound_tick_count;
extern int g_seq_initialized;
extern struct SpuVoiceState g_sound_voice_state;
extern unsigned char g_sound_reverb_dirty;
extern struct GtosSequencer g_seq_state;
extern short g_seq_tick_rate;

/* Shared lookup tables (.rdata). */
extern const unsigned short voice_pitch_table[384];
extern const unsigned short seq_velocity_table[128];
extern const unsigned short voice_pan_table[128];

/* Core SPU voice driver. */
void sound_init(void);
void sound_set_rate(int rate);
void sound_update(void);
void sound_flush_voices(void);
void sound_quit(void);

int spu_set_reverb_mode(int mode, ...);
void spu_set_reverb_enable(int on);
void spu_set_reverb_volume(int left, int right);
void spu_dma_upload(int spu_addr, unsigned char *data, unsigned long size);
struct InstBank *inst_bank_relocate(struct InstBank *b, unsigned int spu_addr);

/* Notes carry eight fractional bits per semitone; 3072 is one octave. */
unsigned short voice_note_to_pitch(int note, int base);
void voice_pan_volume(struct VolPair *dst, int vol, int pan);
void voice_play(signed char *handle, struct VoiceDesc *param);
void voice_stop_all_if_initialized(void);
void voice_stop_all(void);

int voice_alloc(int prio);
void voice_start(int idx, struct VoiceDesc *param);
void voice_key_off(signed char *handle);
void voice_release(signed char *handle);
void voice_set_pitch(signed char *handle, unsigned short pitch);
void voice_set_volume(signed char *handle, struct VolPair *vol);
void voice_set_priority(signed char *handle, unsigned char prio);
void voice_set_reverb(signed char *handle, unsigned char rev);

/* Sequencer driver. */
void seq_driver_init(void);
void seq_set_rate(int tick_rate);
void seq_note_on(struct GtosSequence *seq, struct GtosSeqTrack *trk, int note, int vel, int dur);
void seq_step_tracks(struct GtosSequence *seq);
void seq_update(void);
void seq_unlink(struct GtosSequence *p);
void seq_open(struct GtosSequence *s, struct SeqHdr *hdr, void *inst);
void seq_link(struct GtosSequence *s);
void seq_update_volumes(struct GtosSequence *s);
void seq_play(struct GtosSequence *s);
void seq_stop(struct GtosSequence *s);
struct SeqBank *seq_bank_relocate(struct SeqBank *b);
void seq_fade_start(struct GtosSeqFade *f, int from, int to, int ms);
int seq_fade_tick(struct GtosSeqFade *f);
void seq_set_volume_fade(struct GtosSequence *seq, unsigned short to, int time);
void seq_set_master_fade(unsigned short to, int time);
void seq_set_master_volume(unsigned short vol);

#endif
