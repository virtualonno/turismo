#include "gtmenu_internal.h"

int get_racing_mod_color(void)
{
    int color_idx;

    color_idx = *(char *)&g_gtmenu_part_preview_livery_idx;
    return color_idx;
}
