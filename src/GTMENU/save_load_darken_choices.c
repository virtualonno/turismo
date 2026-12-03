#include "gtmenu_internal.h"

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
