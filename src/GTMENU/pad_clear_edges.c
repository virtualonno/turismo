#include "player_pad.h"

void pad_buttons_clear(PadState *pad) __asm__("pad_clear_edges");
#include "common_pad_buttons_clear.inl"

void pad_buttons_update(PadState *pad, unsigned short buttons) __asm__("pad_update_edges");
#include "common_pad_buttons_update.inl"

int pad_repeat_tick(KeyRepeat *timer, int held)
{
    int delay;
    int count;
    int ret;

    if (held == 0) {
        timer->count = 0;
        ret = 0;
    } else {
        ret = timer->repeat;
        count = timer->count;
        delay = timer->delay;
        count++;
        if (delay == count) {
            ret = -1;
        } else if (delay + ret == count) {
            count = delay;
            ret = -1;
        } else {
            ret = 0;
        }
        timer->count = count;
    }
    return ret;
}
