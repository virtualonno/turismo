#include "choice.h"
#include "menu_input.h"
#include "menu_list.h"
#include "gtos_internal.h"

extern signed char g_gtos_menu_cmd_model_p2;
extern signed char g_gtos_menu_cmd_setting_p2;
extern signed char g_gtos_menu_cmd_gear_p2;
void arcade_cursor_anim_tick(void);
int carcade_poll_player_load(int player);
void carcade_upload_car_step(int maker, int car_slot, int player);
struct MenuInput;
struct MenuList;
int menu_list_update(struct MenuList *list, struct MenuInput *input);
void menu_play_sfx(int index);
void carcade_cancel_all_loads(void);
void carcade_cancel_player_load(int player);
void machine_load_image(int car, int selected, int slot);
struct BannerSlot;
void machine_bind_banner_slot(struct BannerSlot *slots, char *flags, int slot, int banner);
void carcade_select_car_slot(int car, int slot);
int arcade_car_color_count(int maker_index, int car_slot);
int machine_default_color(int color_count, int color_idx, int from_start);
void choice_open_first_gtos(Choice *choice);
int choice_input_gtos(signed char *state, unsigned short *pad);
void choice_restart_slide(char *choice);
void carcade_queue_player_load(int bank);

enum {
    MACHINE_SEL_STEP_MODEL = 1,
    MACHINE_SEL_STEP_HANDLING = 2,
    MACHINE_SEL_STEP_GEAR = 24
};

int machine_select_update(void)
{
    char *p = g_gtos_active_menu_ctx;
    signed char *p_car = &g_gtos_menu_cmd_maker_p1[0];
    char *p_cur = &g_gtos_machine_select_list.selected;
    int r = 0;

    arcade_cursor_anim_tick();
    carcade_poll_player_load(0);
    carcade_upload_car_step(*p_car, *p_cur, 0);
    if (*p != 0) {
        signed char *p_st = &g_gtos_car_sel_step_p1[0];
        switch (*p_st) {
        case MACHINE_SEL_STEP_MODEL:
        {
            int v = menu_list_update(p_cur - 1, p + 2);
            switch (v) {
            case MENU_LIST_RESULT_CANCEL:
                menu_play_sfx(2);
                r = 1;
                carcade_cancel_all_loads();
                carcade_cancel_player_load(0);
                break;
            case MENU_LIST_RESULT_NONE:
            {
                unsigned short btn = ((struct InputState *)p)->pressed;
                int c = g_gtos_car_sel_color_idx[0];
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
                    register signed char *p_c __asm__("$16") = g_gtos_car_sel_color_idx;
                    if (c != *p_c) {
                        menu_play_sfx(0);
                    }
                    *p_c = c;
                }
                break;
            }
            case MENU_LIST_RESULT_MOVED:
            {
                register signed char *p_tr __asm__("$16") = &g_gtos_car_sel_img_slot[0];
                int car;
                int c0;
                car = *p_cur;
                __asm__("" : "=r"(car) : "0"(car));
                c0 = *p_car;
                __asm__("" : "=r"(c0) : "0"(c0));
                *p_tr ^= 1;
                machine_load_image(c0, car, *p_tr);
                machine_bind_banner_slot(machine_select_items, g_gtos_car_sel_p1_stats, car, *p_tr);
                carcade_select_car_slot(car, 0);
                g_gtos_car_sel_color_count[0] = arcade_car_color_count(*p_car, car);
                g_gtos_car_sel_color_idx[0] = machine_default_color(g_gtos_car_sel_color_count[0], car, 0);
                g_gtos_car_sel_rot_angle[0] = 3584;
                break;
            }
            default:
                menu_play_sfx(5);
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
            int v = choice_input_gtos((signed char *)g_gtos_handling_choice_p1, (unsigned short *)(p + 2));
            if (v == MENU_LIST_RESULT_CANCEL) {
                menu_play_sfx(3);
                *p_st = MACHINE_SEL_STEP_MODEL;
            } else if (v != MENU_LIST_RESULT_NONE) {
                menu_play_sfx(5);
                g_gtos_menu_cmd_setting_p1[0] = v;
                g_gtos_menu_cmd_setting_p2 = v;
                *p_st = MACHINE_SEL_STEP_GEAR;
                choice_open_first_gtos((Choice *)g_gtos_gear_choice_p1);
            }
            break;
        }
        case MACHINE_SEL_STEP_GEAR:
        {
            int v = choice_input_gtos((signed char *)g_gtos_gear_choice_p1, (unsigned short *)(p + 2));
            if (v == MENU_LIST_RESULT_CANCEL) {
                menu_play_sfx(3);
                *p_st = MACHINE_SEL_STEP_HANDLING;
                choice_restart_slide(g_gtos_handling_choice_p1);
            } else if (v != MENU_LIST_RESULT_NONE) {
                menu_play_sfx(4);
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
