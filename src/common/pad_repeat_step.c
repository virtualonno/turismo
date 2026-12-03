/* Advances a button's auto-repeat timer and returns -1 when a repeat fires. */
#include "player_pad.h"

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
