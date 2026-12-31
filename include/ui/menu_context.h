#ifndef MENU_CONTEXT_H
#define MENU_CONTEXT_H

#include "input/player_pad.h"
#include "graphics/ordering_table.h"
#include "ui/gt_screen_descriptor.h"

/*
 * A running menu: its two pads, its stack of screens and the slide between
 * two screens. A slide offset counts down from the screen's extent to 0.
 */
struct MenuContext {
    char active[2];             /* pads 1 and 2 take input */
    PadState controllers[2];
    unsigned char *pad_raw[2];  /* pad_raw_buffer() of ports 0 and 4 */
    struct OtNode ot_node;
    struct GTScreenDescriptor *leaving;     /* the screen a slide carries out */
    struct GTScreenDescriptor *screens[16];
    signed char depth;          /* index of the top screen */
    char exiting;
    unsigned char footer_mode;
    signed char slide;          /* MENU_SCREEN_SLIDE_* */
    unsigned char pad_0[2];
    short slide_x, slide_y;
    short width, height;
    short step_x, step_y;       /* offset taken off per frame */
    char use_bmp_header;
};

void menu_draw_screen(struct MenuContext *ctx, int x_off, int y_off, int mode);

enum {
    MENU_SCREEN_SLIDE_NONE,
    MENU_SCREEN_SLIDE_RIGHT,    /* x: the new screen enters from the left */
    MENU_SCREEN_SLIDE_LEFT,     /* x: the new screen enters from the right */
    MENU_SCREEN_SLIDE_DOWN,     /* y: the new screen enters from the top */
    MENU_SCREEN_SLIDE_UP        /* y: the new screen enters from the bottom */
};

enum {
    MENU_ACTION_STAY = 0,
    MENU_ACTION_POP = 1,
    MENU_ACTION_POP_TWO = 2,
    MENU_ACTION_PUSH = 3,
    MENU_ACTION_SLIDE_RIGHT = 5,
    MENU_ACTION_SLIDE_LEFT = 6,
    MENU_ACTION_ESCAPE = 7
};

#endif
