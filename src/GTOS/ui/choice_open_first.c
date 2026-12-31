#include "screens/choice.h"
#include "input/player_pad.h"
#include "screens/screens_decls.h"
/* Two-option prompt: opens it with the first option selected. */

void choice_open_first_gtos(Choice *choice)
{
    choice->selected = 0;
    choice->countdown = 12;
}

/* Two-option prompt: opens it with the second option selected. */

void choice_open_second_gtos(Choice *choice)
{
    choice->selected = 1;
    choice->countdown = 12;
}

/* Restarts the slide of a choice, the record choice_open_first_gtos opens. */
void choice_restart_slide(Choice *choice)
{
    choice->countdown = 12;
}

void play_sfx_sample(int index, int vol, int pan, int prio);

int choice_input_gtos(Choice *state, PadState *pad)
{
    int r = -1;
    if (state->countdown <= 0) {
        unsigned int m = pad->trig | pad->rep;
        if (m & 0x80) {
            play_sfx_sample(0, 16384, 64, 0);
            state->selected = 0;
        }
        if (m & 0x20) {
            play_sfx_sample(0, 16384, 64, 0);
            state->selected = 1;
        }
        if (pad->trig & 0x6000) {
            r = state->selected;
        }
        if (pad->trig & 0x9000) {
            r = -2;
        }
    }
    return r;
}
