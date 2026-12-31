#include "input/menu_input.h"
#include "result_menu.h"

/* VS results screen update: turns the car, steps the timed reveal and, once it
   is shown, leaves for the next screen on a button press. */
#include "../gtmain_internal.h"

enum {
    VS_RESULT_TICK_HEADER = 100,
    VS_RESULT_TICK_TOTAL = 112,
    VS_RESULT_TICK_READY = 118
};

asm("\t.extern\tg_gtmain_menu_work_area, 0x1f000\n");

int vs_result_update(void)
{
    struct InputState *input = (struct InputState *)g_gtmain_menu_runner_ptr;
    int result = 0;
    struct ResultMenu *menu;
    unsigned short timer;

    result_spin_car();
    menu_bgm_poll();
    menu = &RESULT_MENU;
    switch (RESULT_MENU.timer) {
    case VS_RESULT_TICK_TOTAL:
        menu_play_sfx(MENU_SFX_SLIDE);
        timer = RESULT_MENU.timer;
        menu->total_slide = 6;
        RESULT_MENU.timer = timer + 1;
        break;
    case VS_RESULT_TICK_READY:
        scroll_menu_clamp_window(&menu->scroll);
        if ((input->pressed & 0xff0f) != 0) {
            menu_play_sfx(MENU_SFX_SELECT);
            result = 3;
            menu_stack_push(&g_gtmain_menu_exit_screen_desc);
        }
        break;
    case VS_RESULT_TICK_HEADER:
        menu_play_sfx(MENU_SFX_SLIDE);
        /* fallthrough */
    default:
        menu->timer++;
        break;
    }
    result_animate();
    return result;
}
