#include "gtmenu_internal.h"

typedef struct {
    int f0;
    unsigned char tail_padding[0x210];
} MenuBrowserConfig;

extern MenuBrowserConfig g_gtmenu_browser_config;

void reset_cursor_timer(void)
{
    *(short *)&g_gtmenu_cursor_settle_frames = *(short *)&g_gtmenu_browser_config;
}
