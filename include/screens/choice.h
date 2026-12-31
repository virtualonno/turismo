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
extern Choice g_gtmain_mc_dialog_choices_0;
extern Choice g_gtmain_mc_dialog_choices_1;
extern Choice g_gtmain_mc_dialog_choices_2;
extern Choice g_gtmain_mc_choice_yes_no;

void choice_open_first(Choice *choice);
void choice_open_second(Choice *choice);
int choice_input(Choice *choice, unsigned short *pad);

struct PadState;
void choice_open_first_gtos(Choice *choice);
void choice_restart_slide(Choice *choice);
int choice_input_gtos(Choice *choice, struct PadState *pad);


extern void choice_draw(unsigned int *ot, Choice *choice, int x, int y, int fade, int highlight, int from_left, int below);
extern void choice_open_second_gtos(Choice *);

#endif
