#include "gtmenu_internal.h"

/* Set the menu cursor's first two state bytes, each to whether its argument is non-zero. */

void set_cursor_visibility(int flag1, int flag0)
{
    g_gtmenu_cursor_vis_flags[1] = flag1 != 0;
    g_gtmenu_cursor_vis_flags[0] = flag0 != 0;
}

typedef struct {
    int f0;
    unsigned char tail_padding[0x210];
} MenuBrowserConfig;

extern MenuBrowserConfig g_gtmenu_browser_config;

void reset_cursor_timer(void)
{
    *(short *)&g_gtmenu_cursor_settle_frames = *(short *)&g_gtmenu_browser_config;
}
