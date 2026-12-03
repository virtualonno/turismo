#include <stdio.h>
#include "car_preview.h"
#include "gt_crt.h"
#include "gt_screen_descriptor.h"
#include "keyboard_input.h"
#include "machine_get.h"
#include "menu_input.h"
#include "race_font.h"
#include "result_menu.h"
#include "gtmain_internal.h"

/* Speed-test results screen update: turns the car, steps the timed reveal and,
   on a button press, goes to name entry for a ranked result. */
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
        menu_play_sfx(1);
        menu->lap_slide = 6;
        menu->laps_shown++;
        menu->timer++;
        break;
    case SPEED_TEST_STEP_SHOW_TOTAL:
        menu_play_sfx(1);
        menu->total_slide = 6;
        menu->timer++;
        break;
    case SPEED_TEST_STEP_WAIT_INPUT:
        if (input->pressed & 0xff0f) {
            menu_play_sfx(4);
            next = (int)&g_gtmain_menu_exit_screen_desc;
            if (menu->rank >= 0) {
                next = (int)&name_entry_screen;
            }
            menu_stack_push((struct GTScreenDescriptor *)next);
            result = 3;
        }
        break;
    case SPEED_TEST_STEP_TITLE_SFX:
    case SPEED_TEST_STEP_LAP_SFX:
        menu_play_sfx(1);
        /* fall through */
    default:
        menu->timer++;
        break;
    }
    result_animate();
    return result;
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_gtmain_fmt_speed_kmh[];
#endif
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_str_result[];
extern char k_gtmain_str_you_get_new_record[];
extern char k_gtmain_str_time[];
extern char k_gtmain_str_ranking[];
extern char k_gtmain_str_max_speed[];
extern char k_gtmain_str_out_of_ranking[];
extern char k_gtmain_fmt_rank_th[];
extern char k_gtmain_str_ordinal_1st[];
extern char k_gtmain_str_ordinal_2nd[];
extern char k_gtmain_str_ordinal_3rd[];
#endif
extern char *g_gtmain_speed_test_result_title_ptr;
extern char k_gtmain_empty_label_str[];
extern short g_gtmain_player_car_ids[];
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_loc_string_block[];
extern char *g_gtmain_west_rank_ordinal_ptrs[];
#endif
void result_start_music(int mode);
int car_name_by_index(int car_index);
char *format_race_time(char *buf, unsigned int time_ms);

extern char k_gtmain_podium_rank_color_table[][4];
void result_draw_time_row(int ot, int x, int y, const char *text, int fade, int slide, int record, int lap, int alternate);
void draw_text_slide_in_fast(int ctx, int x, int y, char *text, int brightness, int frames, int color);
void result_draw_names(int ot, int x, int y, int brightness);
int menu_gray_color(int level);
void font_set_face(int font);
void font_set_mode(int mode);
void font_set_tint(unsigned int rgb);
int font_string_width(int font, char *s);

int speed_test_result_draw(int ot, int x, int y, int fb_y, int fade)
{
    char buf[32];
    struct ResultMenu *w;
    const char *label;
    const char *rank_str;
    int col;
    int x_val;
    int ranked;
    int is_max;
    int rank;

    rank = RESULT_MENU.rank;
    is_max = RESULT_MENU.mode == 3;
    ranked = rank >= 0;
    w = &RESULT_MENU;
#if defined(VERSION_US) || defined(VERSION_EU)
    label = g_gtmain_loc_string_block + 0xae0;
    if (is_max) {
        label = g_gtmain_loc_string_block + 0xaf2;
    }
#else
    label = k_gtmain_str_time;
    if (is_max) {
        label = k_gtmain_str_max_speed;
    }
#endif
    if (ranked) {
        x_val = x + 100;
#if defined(VERSION_US) || defined(VERSION_EU)
        switch (rank) {
        case 0:
        case 1:
        case 2:
            rank_str = g_gtmain_west_rank_ordinal_ptrs[rank];
            col = k_gtmain_podium_rank_color_table[rank][(int)RESULT_MENU.color_cycle];
            break;
        default:
            crt_sprintf_gtos_alias(buf, g_gtmain_loc_string_block + 0xb21, w->rank + 1);
            rank_str = buf;
            col = 3;
            break;
        }
#else
        switch (rank) {
        case 0:
            rank_str = k_gtmain_str_ordinal_1st;
            col = k_gtmain_podium_rank_color_table[0][(int)RESULT_MENU.color_cycle];
            break;
        case 1:
            rank_str = k_gtmain_str_ordinal_2nd;
            col = k_gtmain_podium_rank_color_table[1][(int)RESULT_MENU.color_cycle];
            break;
        case 2:
            rank_str = k_gtmain_str_ordinal_3rd;
            col = k_gtmain_podium_rank_color_table[2][(int)RESULT_MENU.color_cycle];
            break;
        default:
            crt_sprintf_gtos_alias(buf, k_gtmain_fmt_rank_th, w->rank + 1);
            rank_str = buf;
            col = 3;
            break;
        }
#endif
    } else {
        x_val = x + 124;
#if defined(VERSION_US) || defined(VERSION_EU)
        rank_str = g_gtmain_loc_string_block + 0xb08;
#else
        rank_str = k_gtmain_str_out_of_ranking;
#endif
        col = 5;
    }

    font_set_face(RACE_FONT_8);
    font_set_mode(0);
    result_draw_names(ot, x + 160, y + 48, fade);
    font_set_face(RACE_FONT_12);
    font_set_tint(menu_gray_color(fade >> 1));
    if (w->timer >= 54) {
        draw_text_slide_in_fast(ot, x + 40, y + 80, label, fade, w->timer - 54, 3);
    }
    if (w->timer >= 78) {
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_text_slide_in_fast(ot, x + 40, y + 128, g_gtmain_loc_string_block + 0xae7, fade, w->timer - 78, 3);
#else
        draw_text_slide_in_fast(ot, x + 40, y + 128, k_gtmain_str_ranking, fade, w->timer - 78, 3);
#endif
    }
    if (w->total_slide >= 0) {
        result_draw_time_row(ot, x_val, y + 96, w->total_text, fade, w->total_slide, ranked, -1, is_max);
    }
    font_set_face(RACE_FONT_24);
    if (w->timer >= 90) {
        int hw = (font_string_width(3, rank_str) >> 1) - 160;
        draw_text_slide_in_fast(ot, x - hw, y + 144, rank_str, fade, w->timer - 90, col);
    }
    draw_car_preview(ot + 8, x + 160, y + 136, w->car_yaw, 630, 0, 3, 2);
    return 0;
}

int speed_test_result_init(void)
{
    struct ResultMenu *state = (struct ResultMenu *)g_gtmain_menu_work_area;

#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_speed_test_result_title_ptr = g_gtmain_loc_string_block + 0x6c3;
    if (RESULT_MENU.rank >= 0) {
        g_gtmain_speed_test_result_title_ptr = g_gtmain_loc_string_block + 0x6cd;
    }
#else
    g_gtmain_speed_test_result_title_ptr = k_gtmain_str_result;
    if (RESULT_MENU.rank >= 0) {
        g_gtmain_speed_test_result_title_ptr = k_gtmain_str_you_get_new_record;
    }
#endif
    RESULT_MENU.car_name = (char *)car_name_by_index(g_gtmain_player_car_ids[0]);
    RESULT_MENU.course_name = k_gtmain_empty_label_str;
    if (RESULT_MENU.mode == 3) {
        if (RESULT_MENU.total > 10000) {
            RESULT_MENU.total = 9999;
        }
#if defined(VERSION_US) || defined(VERSION_EU)
        crt_sprintf_gtos_alias(state->total_text, g_gtmain_loc_string_block + 0xb26, RESULT_MENU.total);
#else
        crt_sprintf_gtos_alias(state->total_text, g_gtmain_fmt_speed_kmh, RESULT_MENU.total);
#endif
    } else {
        format_race_time(state->total_text, RESULT_MENU.total);
    }
    result_start_music(state->mode);
    return 0;
}

/* Name-entry screen after a results screen: the keyboard update, which on
   confirming writes the name into the new records, and its drawing. */
KbState name_entry_keyboard = { 0, 0, { 0, 0 }, 0, 0xffff, 3, 0, 0 };
void keyboard_draw(int ot, KbState *edit, int x, int y, int shade);


enum {
    NAME_ENTRY_KB_CANCEL = -2,
    NAME_ENTRY_KB_ACTIVE = -1,
    NAME_ENTRY_KB_DONE = 0
};

enum {
    NAME_ENTRY_MODE_ARCADE_TT = 0,
    NAME_ENTRY_MODE_ARCADE_RACE = 1,
    NAME_ENTRY_MODE_SPEED_400M = 3,
    NAME_ENTRY_MODE_SPEED_1000M = 4,
    NAME_ENTRY_MODE_GT_TT = 5,
    NAME_ENTRY_MODE_HIFI_RACE = 6,
    NAME_ENTRY_MODE_SPOT_TT = 7,
    NAME_ENTRY_MODE_FREE_RUN = 8
};

int name_entry_update(void)
{
    char *pad = (char *)g_gtmain_menu_runner_ptr;
    struct ResultMenu *menu = &RESULT_MENU;
    int ret = 0;
    int save_last = 0;

    menu_bgm_poll();
    if (*pad != 0) {
        switch (keyboard_input(&name_entry_keyboard, (unsigned short *)(pad + 2))) {
        case NAME_ENTRY_KB_DONE:
            switch (menu->mode) {
            case NAME_ENTRY_MODE_ARCADE_TT:
                if (menu->new_record & 1) {
                    crt_strcpy(menu->lap_records, menu->name);
                    printf("new lap <%s>\n", menu->lap_records);
                }
                if (menu->new_record & 2) {
                    crt_strcpy(menu->total_records, menu->name);
                    printf("new total <%s>\n", menu->total_records);
                }
                break;
            case NAME_ENTRY_MODE_GT_TT:
            case NAME_ENTRY_MODE_SPOT_TT:
            case NAME_ENTRY_MODE_FREE_RUN:
                if (menu->new_record & 1) {
                    crt_strcpy(menu->lap_records, menu->name);
                    printf("new lap <%s>\n", menu->lap_records);
                }
                if (menu->new_record & 2) {
                    crt_strcpy(menu->total_records, menu->name);
                    printf("new total <%s>\n", menu->total_records);
                }
                save_last = 1;
                break;
            case NAME_ENTRY_MODE_ARCADE_RACE:
            case NAME_ENTRY_MODE_HIFI_RACE:
                if (menu->new_record & 1) {
                    crt_strcpy(menu->lap_records, menu->name);
                    printf("lap name <%s>\n", menu->lap_records);
                }
                if (menu->rank >= 0) {
                    crt_strcpy(menu->total_records + menu->rank * 20, menu->name);
                    printf("new total <%s>\n", menu->total_records + menu->rank * 20);
                }
                break;
            case NAME_ENTRY_MODE_SPEED_400M:
            case NAME_ENTRY_MODE_SPEED_1000M:
                if (menu->rank >= 0) {
                    crt_strcpy(menu->lap_records + menu->rank * 28, menu->name);
                    printf("drug name %d <%s><%s>\n", menu->rank, menu->name, menu->lap_records + menu->rank * 28);
                }
                save_last = 1;
                break;
            default:
                printf("????? unknown game mode.\n");
                break;
            }
            if (save_last != 0) {
                crt_strcpy(g_gtmain_player_name_entry_buf, menu->name);
            }
            menu_play_sfx(4);
            if (menu->give_machine != 0) {
                machine_get_setup(&menu->machine_get, 1, &g_gtmain_menu_exit_screen_desc, 17, 1);
                menu_stack_push(&machine_get_screen);
            } else {
                menu_stack_push(&g_gtmain_menu_exit_screen_desc);
            }
            ret = 3;
            break;
        case NAME_ENTRY_KB_CANCEL:
            menu_play_sfx(6);
            break;
        case NAME_ENTRY_KB_ACTIVE:
            break;
        }
    }
    return ret;
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
int name_entry_draw(int ot, int x, int y, int fb_y, int brightness)
{
    int kb_x;

    kb_x = x + 0x20;
    keyboard_draw(ot, (int)&name_entry_keyboard, kb_x, y + 0x38, brightness);
    return 0;
}
#endif

#ifdef VERSION_EU

#endif

#ifdef VERSION_US

#endif
