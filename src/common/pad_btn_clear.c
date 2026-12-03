#include "player_pad.h"

void pad_buttons_clear(PadState *pad) __asm__("pad_btn_clear");
#include "common_pad_buttons_clear.inl"

void pad_buttons_update(PadState *pad, unsigned short buttons) __asm__("pad_btn_update");
#include "common_pad_buttons_update.inl"
