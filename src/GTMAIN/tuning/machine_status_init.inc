#include <sys/types.h>
#include <stdio.h>
#include "../gtmain_internal.h"
struct TuneCursorHeader;

int machine_status_init(void)
{
    printf((int)"machine status init\n");
    tune_icon_menu_reset((struct TuneIconScrollMenu *)&g_gtmain_change_parts_group_cursor);
    tune_icon_menu_reset((struct TuneIconScrollMenu *)&tune_viewport_cursor);
    *(char *)&g_gtmain_tune_submenu_state = 0;
    return 0;
}
