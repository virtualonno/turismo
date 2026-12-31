#ifndef GT_BOOT_DOMAIN_DECLS_H
#define GT_BOOT_DOMAIN_DECLS_H

#include "boot_internal.h"

extern int g_boot_prim_buf_idx;
extern void store_gtos_state(GtosSpuState *state);
extern KeyRepeat g_boot_key_repeat_default;
extern void pad_decode_packet(PadState *pad, PadPacket *packet);
extern void pad_state_reset(PadState *pad);

#endif
