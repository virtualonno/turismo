#include "choice.h"
/* Two-option prompt: opens it with the first option selected. */

void choice_open_first_gtos(Choice *choice)
{
    choice->selected = 0;
    choice->countdown = 12;
}

/* Two-option prompt: opens it with the second option selected. */

void choice_open_second_gtos(int arg)
{
    Choice *choice = (Choice *)arg;

    choice->selected = 1;
    choice->countdown = 12;
}

/* Restarts the slide of a choice, the record choice_open_first_gtos opens. */
void choice_restart_slide(char *choice)
{
    choice[13] = 12;
}

void play_sfx_sample(int, int, int, int);

int choice_input_gtos(signed char *state, unsigned short *pad)
{
    int r = -1;
    if (state[13] <= 0) {
        unsigned int m = pad[2] | pad[4];
        if (m & 0x80) {
            play_sfx_sample(0, 16384, 64, 0);
            state[12] = 0;
        }
        if (m & 0x20) {
            play_sfx_sample(0, 16384, 64, 0);
            state[12] = 1;
        }
        if (pad[2] & 0x6000) {
            r = state[12];
        }
        if (pad[2] & 0x9000) {
            r = -2;
        }
    }
    return r;
}
