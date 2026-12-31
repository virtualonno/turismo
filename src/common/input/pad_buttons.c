/* Pad button state helpers: reset button words, latch pressed/released edges,
 * and advance auto-repeat timers. */
#include "input/player_pad.h"
#include "input/input_decls.h"

void pad_buttons_clear(PadState *pad)
{
    pad->edge_mask = 0;
    pad->held = 0;
    pad->trig = 0;
    pad->rel = 0;
}

void pad_buttons_update(PadState *pad, unsigned short buttons)
{
    unsigned short edge_mask = pad->edge_mask;
    unsigned short prev = pad->held;
    unsigned short diff;

    pad->edge_mask = 0xffff;
    pad->held = buttons;
    diff = prev ^ buttons;
    pad->trig = edge_mask & (diff & buttons);
    pad->rel = edge_mask & (diff & prev);
}

/* Advances a button's auto-repeat timer and returns -1 when a repeat fires. */
int pad_repeat_step(KeyRepeat *timer, int pressed)
{
    int ret;
    int count;
    int delay;

    if (pressed == 0) {
        timer->count = 0;
        ret = 0;
    } else {
        ret = timer->repeat;
        delay = timer->delay;
        count = timer->count;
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
