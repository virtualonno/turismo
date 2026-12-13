/* Shared driver state. IDO rounds both allocations to 16-byte sizes. */
#include "bss_layout.h"
#include "spu_voice.h"
#include "sequencer.h"

struct SoundDriverState {
    struct SpuVoiceState voice_pool;
    unsigned char voice_pool_tail_gap[8];
    struct GtosSequencer sequencer;
    unsigned char sequencer_tail_gap[12];
};

BSS_ASSERT(sizeof(struct SpuVoiceState) == 968);
BSS_ASSERT(sizeof(struct GtosSequencer) == 724);
BSS_ASSERT(BSS_OFFSETOF(struct SpuVoiceState, voices) == 8);
BSS_ASSERT(BSS_OFFSETOF(struct GtosSequencer, rate) == 4);
BSS_ASSERT(sizeof(struct SoundDriverState) == 0x6b0);

static struct SoundDriverState driver;

asm(
    "\t.globl\tg_sound_voice_state\ng_sound_voice_state = driver\n"
    "\t.globl\tg_sound_reverb_active\ng_sound_reverb_active = driver + 1\n"
    "\t.globl\tg_sound_reverb_dirty\ng_sound_reverb_dirty = driver + 2\n"
    "\t.globl\tg_sound_voices\ng_sound_voices = driver + 8\n"
    "\t.globl\tg_seq_state\ng_seq_state = driver + 0x3d0\n"
    "\t.globl\tg_seq_tick_rate\ng_seq_tick_rate = driver + 0x3d4\n"
);
