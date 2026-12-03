/* Clears the 640x480 display to black over four vblanks. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include "gtend_internal.h"

extern ClearRect k_gtend_clear_screen_rect;

void clear_screen(void)
{
    int frame;

    disp_put_draw_env(0);
    frame = 0;
    do {
        ClearImage((RECT *)&k_gtend_clear_screen_rect, 0, 0, 0);
        VSync(0);
        ++frame;
    } while ((unsigned char)(frame < 4) != 0);
}
