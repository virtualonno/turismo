#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "disp_state.h"

extern DispState g_disp_state;

void disp_put_disp_env(int use_back)
{
    DispState *ds = &g_disp_state;
    int idx = (use_back == 0) ? ds->front : ds->back;

    PutDispEnv(&ds->disp[idx]);
}

void disp_put_draw_env(int use_back)
{
    DispState *ds = &g_disp_state;
    int idx = (use_back == 0) ? ds->front : ds->back;

    PutDrawEnv(&ds->draw[idx]);
}
