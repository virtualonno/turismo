#ifndef PAD_RAW_H
#define PAD_RAW_H

#include "player_pad.h"

extern void pad_update_buttons(PadState *pad, unsigned char *buf);
extern void reset_pad_state(PadState *pad);

#endif
