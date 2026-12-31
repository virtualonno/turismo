#include "../frame_loop.h"
#include "input/player_pad.h"
#include "region.h"
#include "../gtos_domain_decls.h"
#include "ui/ui_decls.h"
#include "font/font_glyph.h"
#include "gt_crt.h"

void font_init_alias(int);

void menu_init(FrameLoop *loop)
{
    menu_setup_ot_buffers();
    disp_init_mode(GTOS_MENU_DISP_MODE);
    g_key_repeat_default.delay = 30;
    g_key_repeat_default.repeat = 10;
    disp_set_vsync(1);
    disp_set_bg_color(1, 0, 0, 0);
    font_init_alias(5);
    crt_memset(loop, 0, sizeof(*loop));
    loop->draw = menu_draw_frame;
    /* frame_loop_exec ignores update's return value; menu_update_frame returns int. */
    loop->update = (void (*)(void))menu_update_frame;
    loop->is_done = menu_is_exiting;
    loop->after_swap = kanji_cache_flush;
}
