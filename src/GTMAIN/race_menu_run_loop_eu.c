#include "gtmain_internal.h"
#include "frame_loop.h"

#ifdef VERSION_EU
extern int g_gtmain_eu_xa_poll_state;
extern char g_gtmain_eu_menu_root_state[];
void menu_context_init_gtmain(int menu);
void race_menu_loop_setup_eu(FrameLoop *loop);

int race_menu_run_loop_eu(void)
{
    int loop_ctx[10];

    *(char *)&g_gtmain_eu_xa_poll_state = 0;
    race_menu_loop_setup_eu((FrameLoop *)&loop_ctx);
    menu_context_init_gtmain((int)g_gtmain_eu_menu_root_state);
    return 0 - (unsigned char)((run_frame_loop((FrameLoop *)&loop_ctx) ^ 2) == 0);
}
#endif
