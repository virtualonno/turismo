/* Race result screen: laps and totals slide in, then the pad leaves for name entry or the exit screen. */
#include "menu_scroll.h"
#include "menu_input.h"
#include "gt_screen_descriptor.h"
#include "scroll_menu.h"
#include "result_menu.h"
#include "gtmain_internal.h"


extern struct GTScreenDescriptor name_entry_screen;
asm("\t.extern\tname_entry_screen, 28\n");

extern struct GTScreenDescriptor g_gtmain_menu_exit_screen_desc;

int result_update(void)
{
    struct InputState *input = (struct InputState *)g_gtmain_menu_runner_ptr;
    int result = 0;
    struct ResultMenu *state = (struct ResultMenu *)g_gtmain_menu_work_area;
    int step;
    unsigned short *keys;
    int buttons;
    int position;

    result_spin_car();
    menu_bgm_poll();
    switch (state->timer) {
    case 126:
        if (state->laps_shown >= state->lap_count) {
            state->timer = 127;
        } else {
            state->timer = 114;
            scroll_menu_set_selected_gtmain(&state->scroll, state->laps_shown - 1);
        }
        break;
    case 114:
        menu_play_sfx_gtmain(1);
        state->lap_slide = 6;
        state->laps_shown++;
        step = 1;
        if (state->laps_shown >= 3) {
            step = (state->laps_shown - 2) / 2 + 1;
            if (state->timer + step >= 126) {
                state->timer = 126;
                step = 0;
            }
        }
        state->timer += step;
        break;
    case 90:
        menu_play_sfx_gtmain(1);
        state->total_slide = 6;
        state->timer++;
        break;
    case 66:
        menu_play_sfx_gtmain(1);
        state->rank_slide = 6;
        state->timer++;
        break;
    case 127:
        if (state->lap_count >= 4) {
            buttons = input->pressed | input->repeated;
            position = state->scroll.selected;
            keys = &input->edge_mask;
            if (buttons & 0x400) {
                menu_play_sfx_gtmain(0);
                scroll_menu_set_selected_gtmain(&state->scroll, position - 10);
            } else if (buttons & 0x800) {
                menu_play_sfx_gtmain(0);
                scroll_menu_set_selected_gtmain(&state->scroll, position + 10);
            } else {
                scroll_menu_input(&state->scroll, keys);
            }
        }
        scroll_menu_clamp_window(&state->scroll);
        if (input->pressed & 0xff0f) {
            menu_play_sfx_gtmain(4);
            {
                enum {
                    RES_UPD_MODE_TIME_TRIAL = 1,
                    RES_UPD_MODE_NO_ENTRY = 5,
                    RES_UPD_MODE_HIFI = 6
                };
                switch (state->mode) {
                case RES_UPD_MODE_TIME_TRIAL:
                case RES_UPD_MODE_HIFI:
                    if ((state->rank >= 0) | (state->new_record != 0))
                        menu_stack_push((int)&name_entry_screen);
                    else
                        menu_stack_push((int)&g_gtmain_menu_exit_screen_desc);
                    break;
                default:
                    if (state->new_record)
                        menu_stack_push((int)&name_entry_screen);
                    else
                        menu_stack_push((int)&g_gtmain_menu_exit_screen_desc);
                    break;
                case RES_UPD_MODE_NO_ENTRY:
                    menu_stack_push((int)&g_gtmain_menu_exit_screen_desc);
                    break;
                }
            }
            result = 3;
        }
        break;
    case 54:
        if (state->mode < 9) {
            if (state->mode >= 7)
                state->timer = 78;
        }
    case 78:
    case 102:
        menu_play_sfx_gtmain(1);
    default:
        scroll_menu_sync_previous_gtmain(&state->scroll);
        state->timer++;
        break;
    }
    result_animate();
    return result;
}
