#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "menu_draw_area.h"
#include "gtmenu_internal.h"
/* Front ordering-table submission and reset. */

static void submit_front_ot(void)
{
    enum { FRONT_BUFFER = 0 };
    int ot;

    ot = get_front_ot();
    set_menu_draw_area((void *)ot);
    disp_draw_ot(FRONT_BUFFER);
    disp_reset_ot(FRONT_BUFFER);
}

/* Menu drawing-area commands. */

void add_draw_area(void *ot, RECT *rect);

void set_menu_draw_area(void *ot)
{
    union {
        RECT rect;
        int origin;
    } clip;

    clip.rect.w = 640;
    clip.origin = 0;
#ifdef VERSION_EU
    clip.rect.h = 512;
#else
    clip.rect.h = 480;
#endif
    add_draw_area(ot, &clip.rect);
}
