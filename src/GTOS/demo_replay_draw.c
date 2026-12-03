#include "gtos_internal.h"

void replay_list_draw(int, int, int, int, int, int, int);
void draw_menu_background(int ot, int x, int y, int r, int g, int b);

int demo_replay_draw(int ot, int x, int y, int state, int shade)
{
    int h;
    replay_list_draw(ot, x, y, state, shade, 3, 0);
    h = shade >> 1;
    draw_menu_background(ot + 8000, x, y, h, h, h);
    return 0;
}

enum {
    DEMO_REPLAY_LIST_MODE = 3
};

int demo_replay_enter(void)
{
    replay_list_build((int)g_gtos_arcade_archive_buf, 0, DEMO_REPLAY_LIST_MODE, 0, 0, 0);
    return 0;
}
