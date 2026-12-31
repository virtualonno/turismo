/* SPU 24-voice manager state .bss storage (0x3d0 bytes, 16-byte aligned SGI IDO size). */
#include "audio/spu_voice.h"

static unsigned char s_gtend_spu_last_voice;
static unsigned char s_gtend_spu_reverb_configured;
static unsigned char g_sound_reverb_dirty;
static short s_gtend_spu_rate;
static short s_gtend_spu_scale;
static struct BssSpuVoicePool s_gtend_spu_voices;

asm("\t.globl\tg_sound_voice_state\n"
    "g_sound_voice_state = s_gtend_spu_last_voice\n"
    "\t.globl\tg_sound_reverb_dirty\n");
