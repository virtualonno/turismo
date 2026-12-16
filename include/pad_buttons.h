#ifndef PAD_BUTTONS_H
#define PAD_BUTTONS_H

#include "player_pad.h"

extern void pad_buttons_clear(PadState *pad);
extern void pad_buttons_update(PadState *pad, unsigned short buttons);
extern int pad_repeat_step(KeyRepeat *timer, int pressed);

#endif
