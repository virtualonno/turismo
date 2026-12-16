#ifndef PAD_VSYNC_H
#define PAD_VSYNC_H

#include "../src/BOOT/boot_internal.h"

extern KeyRepeat g_boot_key_repeat_default;
extern void pad_decode_packet(PadState *pad, PadPacket *packet);
extern void pad_state_reset(PadState *pad);

#endif
