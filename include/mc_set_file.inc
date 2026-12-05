#include "mcfile.h"
#include "gt_crt.h"

extern int g_gtmain_mc_done_callback;
extern int g_gtmain_mc_prompt_active_flag;
extern int g_gtmain_mc_screen_draw_cb;
extern char g_gtmain_mc_screen_state[];
int menu_screen_noop(void);

void mc_set_file(int is_load, char *buf, char *filename, int mode, int blocks, char *title)
{
    struct mc_file *mc = (struct mc_file *)g_gtmain_mc_screen_state;

    mc->buf = buf;
    mc->mode = mode;
    mc->is_load = is_load;
    mc->filename = filename;
    mc->blocks = blocks;
    crt_strcpy(mc->title, title);
    g_gtmain_mc_screen_draw_cb = (int)menu_screen_noop;
    g_gtmain_mc_done_callback = 0;
}

static int mc_get_op_succeeded(void)
{
    int ok;

    ok = *(char *)&g_gtmain_mc_prompt_active_flag;
    return ok;
}
