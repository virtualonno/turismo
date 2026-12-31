/* Shared driver state. IDO rounds both allocations to 16-byte sizes. */
#include "audio/spu_voice.h"
#include "audio/sequencer.h"

static unsigned char s_sound_last_voice;
static unsigned char s_sound_reverb_configured;
static unsigned char g_sound_reverb_dirty;
static short s_sound_rate;
static short s_sound_scale;
static struct BssSpuVoicePool s_sound_voices;
static struct BssGtosSequencerSlot s_seq_pool;

asm(
    "\t.globl\tg_sound_voice_state\n"
    "g_sound_voice_state = s_sound_last_voice\n"
    "\t.globl\tg_sound_reverb_dirty\n"
    "\t.globl\tg_seq_state\n"
    "g_seq_state = s_seq_pool\n"
);
