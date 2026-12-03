#include "gt_screen_descriptor.h"
#include "menu_input.h"
#include "result_menu.h"

/* Speed-test results screen update: turns the car, steps the timed reveal and,
   on a button press, goes to name entry for a ranked result. */
#include "gtmain_internal.h"
extern struct GTScreenDescriptor name_entry_screen;
extern struct GTScreenDescriptor g_gtmain_menu_exit_screen_desc;

enum {
    SPEED_TEST_STEP_TITLE_SFX = 0,
    SPEED_TEST_STEP_SHOW_TOTAL = 12,
    SPEED_TEST_STEP_LAP_SFX = 24,
    SPEED_TEST_STEP_SHOW_LAP = 36,
    SPEED_TEST_STEP_WAIT_INPUT = 49
};

int speed_test_result_update(void)
{
    struct InputState *input = (struct InputState *)g_gtmain_menu_runner_ptr;
    int result = 0;
    struct ResultMenu *menu;
    short step;
    int next;

    result_spin_car();
    menu_bgm_poll();
    menu = &RESULT_MENU;
    step = menu->timer - 54;
    switch (step) {
    case SPEED_TEST_STEP_SHOW_LAP:
        menu_play_sfx_gtmain(1);
        menu->lap_slide = 6;
        menu->laps_shown++;
        menu->timer++;
        break;
    case SPEED_TEST_STEP_SHOW_TOTAL:
        menu_play_sfx_gtmain(1);
        menu->total_slide = 6;
        menu->timer++;
        break;
    case SPEED_TEST_STEP_WAIT_INPUT:
        if (input->pressed & 0xff0f) {
            menu_play_sfx_gtmain(4);
            next = (int)&g_gtmain_menu_exit_screen_desc;
            if (menu->rank >= 0) {
                next = (int)&name_entry_screen;
            }
            menu_stack_push(next);
            result = 3;
        }
        break;
    case SPEED_TEST_STEP_TITLE_SFX:
    case SPEED_TEST_STEP_LAP_SFX:
        menu_play_sfx_gtmain(1);
        /* fall through */
    default:
        menu->timer++;
        break;
    }
    result_animate();
    return result;
}
