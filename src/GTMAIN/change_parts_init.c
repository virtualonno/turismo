/* Change parts screen: entry, resetting both part cursors and leaving part picking. */
#include <sys/types.h>
#include <stdio.h>
#include "gtmain_internal.h"
struct TuneCursorHeader;
int change_parts_init(void)
{
    printf("change parts init\n");
    tune_icon_menu_reset(&g_gtmain_change_parts_group_cursor);
    tune_icon_menu_reset(g_gtmain_setup_category_cursor);
    *(char *)&g_gtmain_tune_submenu_state = 0;
    return 0;
}
