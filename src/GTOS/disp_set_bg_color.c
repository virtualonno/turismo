#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "display.h"
#include "gtos_internal.h"

void disp_set_bg_color(unsigned char isbg, unsigned char r, unsigned char g, unsigned char b)
{
    DispState *ds = &g_gtos_disp_state;
    int i;

    for (i = 0; i < 2; i++) {
        ds->draw[i].isbg = isbg;
        ds->draw[i].r0 = r;
        ds->draw[i].g0 = g;
        ds->draw[i].b0 = b;
    }
}
