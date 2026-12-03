#include "gtmenu_internal.h"

typedef union {
    struct {
        short x, y;
    } s;
    unsigned int packed;
} BgTilePair;

typedef struct MenuBgFadeState {
    signed char state;
    signed char flag;
    short timer;
} MenuBgFadeState;

extern MenuBgFadeState g_gtmenu_bg_fade_state;

void draw_background_tiles(int unused, short y_off)
{
    void *ot;
    BgTilePair xy;
    BgTilePair wh;

    wh.s.x = 256;
    wh.s.y = 256;
    xy.s.x = 0;
    xy.s.y = y_off;
    ot = (void *)get_ot();
    draw_background_sprite(ot, 10, xy.packed, wh.packed);
    xy.s.x = 256;
    draw_background_sprite(ot, 11, xy.packed, wh.packed);
    xy.s.x = 512;
    wh.s.x = 128;
    draw_background_sprite(ot, 12, xy.packed, wh.packed);
    wh.s.x = 256;
    wh.s.y = 224;
    xy.s.x = 0;
    xy.s.y = y_off + 256;
    draw_background_sprite(ot, 26, xy.packed, wh.packed);
    xy.s.x = 256;
    draw_background_sprite(ot, 27, xy.packed, wh.packed);
    xy.s.x = 512;
    wh.s.x = 128;
    draw_background_sprite(ot, 28, xy.packed, wh.packed);
    if (g_gtmenu_bg_fade_state.state == 1) {
        if (--g_gtmenu_bg_fade_state.timer == 0) {
            g_gtmenu_bg_fade_state.flag = 0;
        }
    }
}
