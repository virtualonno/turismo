/* SPU 24-voice manager state .bss storage (0x3d0 bytes, 16-byte aligned SGI IDO size). */
#include "bss_layout.h"
#include "spu_voice.h"

struct GtendSpuVoiceBss {
    struct SpuVoiceState spu_voice_mgr;
    unsigned char spu_voice_tail_gap[8];
};

BSS_ASSERT(sizeof(struct SpuVoiceState) == 968);
BSS_ASSERT(sizeof(struct GtendSpuVoiceBss) == 0x3d0);
BSS_ASSERT(BSS_OFFSETOF(struct SpuVoiceState, reverb_configured) == 1);
BSS_ASSERT(BSS_OFFSETOF(struct SpuVoiceState, dirty_rev) == 2);
BSS_ASSERT(BSS_OFFSETOF(struct SpuVoiceState, voices) == 8);

static struct GtendSpuVoiceBss s_gtend_spu_bss;

asm("\t.globl\tg_sound_voice_state\n"
    "g_sound_voice_state = s_gtend_spu_bss\n"
    "\t.globl\tg_sound_reverb_active\n"
    "g_sound_reverb_active = s_gtend_spu_bss + 1\n"
    "\t.globl\tg_sound_reverb_dirty\n"
    "g_sound_reverb_dirty = s_gtend_spu_bss + 2\n"
    "\t.globl\tg_sound_voices\n"
    "g_sound_voices = s_gtend_spu_bss + 8\n");
