#ifndef CHOICE_H
#define CHOICE_H

/* A prompt with two options. Opening it sets countdown, the frames the box
 * takes to slide in; it takes no input until countdown reaches zero. */
typedef struct Choice {
    char *title;
    char *options[2];
    signed char selected;
    signed char countdown;
} Choice;

extern char g_gtos_mc_op_allow_cancel;
extern char g_gtmain_mc_choice_allow_cancel;

void choice_open_first(Choice *choice);
void choice_open_second(Choice *choice);
int choice_input(Choice *choice, unsigned short *pad);

struct PadState;
void choice_restart_slide(Choice *choice);
int choice_input_gtos(Choice *choice, struct PadState *pad);

#endif
