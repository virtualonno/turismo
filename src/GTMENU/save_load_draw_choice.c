#include "gtmenu_internal.h"

typedef struct {
    int a, b;
} SaveLoadOptionBox;

struct SaveLoadPulseState;
extern char g_gtmenu_saveload_opt_boxes[];
extern struct SaveLoadPulseState g_gtmenu_saveload_pulse_state;

void pulse_box(int ot, int box, struct PulseState *state);
int darken_box(int ot, int box, int level);

void save_load_draw_choice(int ot, int choice)
{
    pulse_box(ot, (int)&((SaveLoadOptionBox *)g_gtmenu_saveload_opt_boxes)[choice], (struct PulseState *)&g_gtmenu_saveload_pulse_state);
    darken_box(ot, (int)&((SaveLoadOptionBox *)g_gtmenu_saveload_opt_boxes)[choice ^ 1], 128);
}

extern char g_gtmenu_saveload_opt_box1[];

int save_load_darken_choices(int ot)
{
    int ot_copy;

    ot_copy = ot;
    darken_box(ot, (int)g_gtmenu_saveload_opt_boxes, 0xff);
    return darken_box(ot_copy, (int)g_gtmenu_saveload_opt_box1, 0xff);
}

/* Darkens the box of the choice not under the cursor. */

void save_load_darken_other(int ot, int boxes, int slot)
{
    darken_box(ot, boxes + ((slot ^ 1) << 3), 0x80);
}

/* Blacks out the box of the choice not under the cursor. */

int save_load_hide_other(int ot, int boxes, int slot)
{
    return darken_box(ot, boxes + ((slot ^ 1) << 3), 0xff);
}
