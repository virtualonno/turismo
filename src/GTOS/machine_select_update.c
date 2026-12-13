#include "menu_sfx.h"
#include "choice.h"
#include "menu_input.h"
#include "menu_list.h"
#include "gtos_internal.h"

extern signed char g_gtos_menu_cmd_model_p2;
extern signed char g_gtos_menu_cmd_setting_p2;
extern signed char g_gtos_menu_cmd_gear_p2;
int carcade_poll_player_load(int player);
struct MenuInput;
struct MenuList;
int menu_list_update(struct MenuList *list, struct MenuInput *input);
struct BannerSlot;
void machine_bind_banner_slot(struct BannerSlot *slots, char *flags, int slot, int banner);
void choice_open_first_gtos(Choice *choice);

enum {
    MACHINE_SEL_STEP_MODEL = 1,
    MACHINE_SEL_STEP_HANDLING = 2,
    MACHINE_SEL_STEP_GEAR = 24
};

int machine_select_update(void)
{
    char *p = g_gtos_active_menu_ctx;
    signed char *p_car = &g_gtos_menu_cmd_maker_p1[0];
    char *p_cur = (char *)&g_gtos_machine_select_list + 1; /* offset of .selected */
    int r = 0;

    arcade_cursor_anim_tick();
    carcade_poll_player_load(0);
    carcade_upload_car_step(*p_car, *p_cur, 0);
    if (*p != 0) {
        signed char *p_st = &g_gtos_car_sel_step_p1[0];
        switch (*p_st) {
        case MACHINE_SEL_STEP_MODEL:
        {
            int v = menu_list_update((struct MenuList *)(p_cur - 1), (struct MenuInput *)(p + 2));
            int c;
            switch (v) {
            case MENU_LIST_RESULT_CANCEL:
                menu_play_sfx(MENU_SFX_BACK);
                r = 1;
                carcade_cancel_all_loads();
                carcade_cancel_player_load(0);
                break;
            case MENU_LIST_RESULT_NONE:
            {
                unsigned short btn = ((struct InputState *)p)->pressed;
                c = g_gtos_car_sel_color_idx[0];
                if (btn & 0x10) {
                    c--;
                    if (c < 0) {
                        c = g_gtos_car_sel_color_count[0] - 1;
                    }
                }
                if (btn & 0x40) {
                    c++;
                    if (c >= g_gtos_car_sel_color_count[0]) {
                        c = 0;
                    }
                }
                {
                    signed char *p_c = g_gtos_car_sel_color_idx;
                    if (c != *p_c) {
                        menu_play_sfx(MENU_SFX_CURSOR);
                    }
                    *p_c = c;
                }
                break;
            }
            case MENU_LIST_RESULT_MOVED:
            {
                signed char *p_tr = &g_gtos_car_sel_img_slot[0];
                c = *p_cur;
                *p_tr ^= 1;
                machine_load_image(*p_car, c, *p_tr);
                machine_bind_banner_slot(machine_select_items, g_gtos_car_sel_p1_stats, c, *p_tr);
                carcade_select_car_slot(c, 0);
                g_gtos_car_sel_color_count[0] = arcade_car_color_count(*p_car, c);
                g_gtos_car_sel_color_idx[0] = machine_default_color(g_gtos_car_sel_color_count[0], c, 0);
                g_gtos_car_sel_rot_angle[0] = 3584;
                break;
            }
            default:
                menu_play_sfx(MENU_SFX_CONFIRM);
                g_gtos_menu_cmd_model_p1[0] = v;
                g_gtos_menu_cmd_model_p2 = v;
                g_gtos_car_sel_step_p1[0] = MACHINE_SEL_STEP_HANDLING;
                g_gtos_menu_cmd_color_p1[0] = g_gtos_car_sel_color_idx[0];
                choice_open_first_gtos((Choice *)g_gtos_handling_choice_p1);
                break;
            }
            break;
        }
        case MACHINE_SEL_STEP_HANDLING:
        {
            int v = choice_input_gtos((Choice *)g_gtos_handling_choice_p1, (struct PadState *)(p + 2));
            if (v == MENU_LIST_RESULT_CANCEL) {
                menu_play_sfx(MENU_SFX_CANCEL);
                *p_st = MACHINE_SEL_STEP_MODEL;
            } else if (v != MENU_LIST_RESULT_NONE) {
                menu_play_sfx(MENU_SFX_CONFIRM);
                g_gtos_menu_cmd_setting_p1[0] = v;
                g_gtos_menu_cmd_setting_p2 = v;
                *p_st = MACHINE_SEL_STEP_GEAR;
                choice_open_first_gtos((Choice *)g_gtos_gear_choice_p1);
            }
            break;
        }
        case MACHINE_SEL_STEP_GEAR:
        {
            int v = choice_input_gtos((Choice *)g_gtos_gear_choice_p1, (struct PadState *)(p + 2));
            if (v == MENU_LIST_RESULT_CANCEL) {
                menu_play_sfx(MENU_SFX_CANCEL);
                *p_st = MACHINE_SEL_STEP_HANDLING;
                choice_restart_slide((Choice *)g_gtos_handling_choice_p1);
            } else if (v != MENU_LIST_RESULT_NONE) {
                menu_play_sfx(MENU_SFX_SELECT);
                r = 3;
                carcade_cancel_all_loads();
                carcade_queue_player_load(0);
                carcade_select_car_slot(*p_cur, 0);
                g_gtos_menu_cmd_gear_p1[0] = v;
                g_gtos_menu_cmd_gear_p2 = v;
                menu_stack_push((struct GTScreenDescriptor *)g_gtos_course_select_screen);
            }
            break;
        }
        }
    }
    return r;
}
