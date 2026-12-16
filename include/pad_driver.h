#ifndef PAD_DRIVER_H
#define PAD_DRIVER_H

#include "player_pad.h"

extern void player_pad_decode(PadState *pad, PadPacket *packet);
extern void player_pad_reset(PadState *pad);

#endif
