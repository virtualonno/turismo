#include "gt_config.h"
#include "gt_race_manifests.h"
#include "../menu_scroll.h"
#include "ui/gt_screen_descriptor.h"
#include "../tune_setting.h"
#include "../gtmain_internal.h"
#include "screens/choice.h"
#include "input/menu_input.h"
#include "gt_crt.h"
#include "../race_entry.h"
#include "../race_font.h"
#include "physics/tire_slip_physics.h"
#include "tuning/tuning_decls.h"
#include "../gtmain_domain_decls.h"
#include "../gtmain_data_externs.h"


struct GTScreenDescriptor;
/* The race grid and qualifying details use the same screen descriptor. */


#if GT_LOCALE_WEST
struct MenuChoice g_gtmain_pit_choice_transmission = { { g_gtmain_str_tune_transmission, g_gtmain_str_tune_at, g_gtmain_str_tune_mt } };
struct MenuChoice g_gtmain_pit_choice_start_confirm = { { g_gtmain_str_start_qualify_prompt, g_gtmain_str_pit_choice_yes, g_gtmain_str_pit_choice_no } };
struct MenuChoice g_gtmain_pit_choice_exit_confirm = { { g_gtmain_str_skip_qualify_prompt, g_gtmain_str_pit_choice_yes, g_gtmain_str_pit_choice_no } };
#else
struct MenuChoice g_gtmain_pit_choice_transmission = { { k_gtmain_str_transmission, k_gtmain_str_gearbox_at, k_gtmain_str_gearbox_mt } };
struct MenuChoice g_gtmain_pit_choice_start_confirm = { { k_gtmain_str_confirm_start_qualify, k_gtmain_str_yes, k_gtmain_str_no } };
struct MenuChoice g_gtmain_pit_choice_exit_confirm = { { k_gtmain_str_confirm_skip_qualify, k_gtmain_str_yes, k_gtmain_str_no } };
#endif

#if GT_LOCALE_WEST
#define TUNE_FILE_TITLE g_gtmain_str_tune_file_title
#else
#define TUNE_FILE_TITLE k_gtmain_jp_machine_setting_title
#endif

struct MenuScreen g_gtmain_tune_file_screen_desc = {
    0x200,
    TUNE_FILE_TITLE,
    tune_file_input,
    tune_file_draw,
    tune_file_init,
    menu_screen_noop,
    11,
};

enum {
    TUNE_PIT_MAIN = 0,
    TUNE_PIT_START_CONFIRM = 1,
    TUNE_PIT_TRANS_BEFORE_START = 2,
    TUNE_PIT_TRANS_ONLY = 3,
    TUNE_PIT_EXIT_CONFIRM = 4
};

enum {
    PIT_ROW_START = 0,
    PIT_ROW_GRID = 3,
    PIT_ROW_EXIT = 4
};

int tune_pit_input(void)
{
    char *p = (char *)g_gtmain_menu_runner_ptr;
    int ret;
    int r;

    menu_bgm_poll();
    ret = 0;
    if (*p != 0) {
        menu_set_fade_speed(1);
        switch (*(char *)&g_gtmain_tune_submenu_state) {
        case TUNE_PIT_TRANS_BEFORE_START:
        case TUNE_PIT_TRANS_ONLY:
            r = choice_input(&g_gtmain_pit_choice_transmission, p + 2);
            if (r == SCROLL_MENU_CANCEL) {
                menu_play_sfx(MENU_SFX_CANCEL);
                *(char *)&g_gtmain_tune_submenu_state = TUNE_PIT_MAIN;
            } else if (r != SCROLL_MENU_NONE) {
                menu_play_sfx(MENU_SFX_SELECT);
                apply_player_transmission(r);
                if (*(char *)&g_gtmain_tune_submenu_state == TUNE_PIT_TRANS_BEFORE_START) {
                    *(char *)&g_gtmain_pit_menu_status = 1;
                    menu_stack_push(&g_gtmain_menu_exit_screen_desc);
                    ret = 3;
                } else {
                    *(char *)&g_gtmain_pit_menu_status = 0;
                    ret = 1;
                }
            }
            break;
        case TUNE_PIT_EXIT_CONFIRM:
            r = choice_input(&g_gtmain_pit_choice_exit_confirm, p + 2);
            if (r == SCROLL_MENU_CANCEL) {
                menu_play_sfx(MENU_SFX_CANCEL);
                *(char *)&g_gtmain_tune_submenu_state = TUNE_PIT_MAIN;
            } else if (r != SCROLL_MENU_NONE) {
                if (r == 0) {
                    *(char *)&g_gtmain_pit_menu_status = -1;
                    menu_play_sfx(MENU_SFX_SELECT);
                    menu_stack_push(&g_gtmain_menu_exit_screen_desc);
                    ret = 3;
                } else {
                    *(char *)&g_gtmain_tune_submenu_state = TUNE_PIT_MAIN;
                    menu_play_sfx(MENU_SFX_CONFIRM);
                }
            }
            break;
        case TUNE_PIT_START_CONFIRM:
            r = choice_input(&g_gtmain_pit_choice_start_confirm, p + 2);
            if (r == SCROLL_MENU_CANCEL) {
                menu_play_sfx(MENU_SFX_CANCEL);
                *(char *)&g_gtmain_tune_submenu_state = TUNE_PIT_MAIN;
            } else if (r != SCROLL_MENU_NONE) {
                if (r != 0) {
                    *(char *)&g_gtmain_tune_submenu_state = TUNE_PIT_MAIN;
                    menu_play_sfx(MENU_SFX_CONFIRM);
                } else {
                    menu_play_sfx(MENU_SFX_CONFIRM);
                    choice_open_first(&g_gtmain_pit_choice_transmission);
                    *(char *)&g_gtmain_tune_submenu_state = TUNE_PIT_TRANS_BEFORE_START;
                }
            }
            break;
        case TUNE_PIT_MAIN:
        default:
            switch (scroll_menu_input(&tune_pit_menu, (unsigned short *)(p + 2))) {
            case PIT_ROW_TUNE_FILE:
                menu_play_sfx(MENU_SFX_SELECT);
                menu_stack_push(&g_gtmain_tune_file_screen_desc);
                ret = 3;
                break;
            case PIT_ROW_START:
                *(char *)&g_gtmain_tune_submenu_state = TUNE_PIT_START_CONFIRM;
                menu_play_sfx(MENU_SFX_CONFIRM);
                choice_open_second(&g_gtmain_pit_choice_start_confirm);
                break;
            case PIT_ROW_TRANSMISSION:
                menu_play_sfx(MENU_SFX_CONFIRM);
                *(char *)&g_gtmain_tune_submenu_state = TUNE_PIT_TRANS_ONLY;
                choice_open_first(&g_gtmain_pit_choice_transmission);
                break;
            case PIT_ROW_GRID:
                menu_play_sfx(MENU_SFX_SELECT);
                menu_stack_push(&g_gtmain_entry_grid_screen_desc);
                ret = 3;
                break;
            case PIT_ROW_EXIT:
            case SCROLL_MENU_CANCEL:
                *(char *)&g_gtmain_tune_submenu_state = TUNE_PIT_EXIT_CONFIRM;
                menu_play_sfx(MENU_SFX_CONFIRM);
                choice_open_second(&g_gtmain_pit_choice_exit_confirm);
                break;
            }
            break;
        }
    }
    return ret;
}

int tune_pit_draw(int ot, int x, int y, int fb_y, int shade)
{
    scroll_menu_draw((int)ot, &tune_pit_menu, x + 74, y + 80, fb_y, shade, 0, 0);
    switch (*(char *)&g_gtmain_tune_submenu_state) {
    case TUNE_PIT_START_CONFIRM:
        choice_draw(ot, &g_gtmain_pit_choice_start_confirm, x + 160, y + 192, shade, 1, 0, 0);
        break;
    case TUNE_PIT_EXIT_CONFIRM:
        choice_draw(ot, &g_gtmain_pit_choice_exit_confirm, x + 160, y + 192, shade, 0, 0, 0);
        break;
    case TUNE_PIT_TRANS_BEFORE_START:
    case TUNE_PIT_TRANS_ONLY:
        choice_draw(ot, &g_gtmain_pit_choice_transmission, x + 160, y + 192, shade, 1, 0, 0);
        break;
    default:
        tune_help_text_draw(ot, tune_pit_help[tune_pit_menu.selected], x, y, shade);
        break;
    }
    draw_car_course_names(ot, x, y, shade);
    return 0;
}

/* Tune pit menu init: qualifying or race wording for its rows, help and prompts. */



int tune_pit_init(void)
{
    char **help;
    struct GTScreenDescriptor *pit_screen;
    int mode;
    unsigned char flags;
    unsigned char event_kind;
    int kept;
    unsigned char series_class;

    help = tune_pit_help;
    pit_screen = &tune_pit_screen;
    *(char *)&g_gtmain_tune_mc_reload_pending = 0;
    *(char *)&g_gtmain_tune_submenu_state = 0;
    tune_car_info_init();
    set_part_masks();
#if GT_LOCALE_WEST
    pit_screen->title = g_gtmain_pitmenu_locale_text_bank + 0x43;
    g_gtmain_entry_grid_screen_desc.title = (g_gtmain_pitmenu_locale_text_bank + 0x12);
    *(int *)&g_gtmain_pit_choice_start_confirm = (int)(g_gtmain_str_start_qualify_prompt + 0x1c);
    *(int *)&g_gtmain_pit_choice_exit_confirm = (int)(g_gtmain_str_start_qualify_prompt + 0x57);
    (tune_pit_items + PIT_ROW_START)->data = g_gtmain_str_start_qualify_prompt + 0x151;
    tune_pit_items[PIT_ROW_GRID].data = g_gtmain_str_start_qualify_prompt + 0x18f;
    help[4] = (g_gtmain_pitmenu_locale_text_bank + 0x414);
    *help = g_gtmain_pitmenu_locale_text_bank + 0x3b0;
    mode = *(char *)&g_gtmain_pit_menu_status;
    help[3] = (g_gtmain_pitmenu_locale_text_bank + 0x442);
    if (mode == 0) {
        pit_screen->title = g_gtmain_pitmenu_locale_text_bank + 0x26;
        tune_details_screen.title = g_gtmain_pitmenu_locale_text_bank;
        *(int *)&g_gtmain_pit_choice_start_confirm = (int)g_gtmain_str_start_qualify_prompt;
        *(int *)&g_gtmain_pit_choice_exit_confirm = (int)(g_gtmain_str_start_qualify_prompt + 0x3b);
        (tune_pit_items + PIT_ROW_START)->data = g_gtmain_str_start_qualify_prompt + 0x137;
        tune_pit_items[PIT_ROW_GRID].data = g_gtmain_str_start_qualify_prompt + 0x17a;
        help[4] = (g_gtmain_pitmenu_locale_text_bank + 0x3f9);
        *help = g_gtmain_pitmenu_locale_text_bank + 0x3a0;
        help[3] = (g_gtmain_pitmenu_locale_text_bank + 0x428);
    }
#else
    pit_screen->title = (char *)k_gtmain_jp_race_pit_title;
    g_gtmain_entry_grid_screen_desc.title = k_gtmain_jp_race_grid_title;
    *(int *)&g_gtmain_pit_choice_start_confirm = (int)k_gtmain_str_confirm_start_race;
    *(int *)&g_gtmain_pit_choice_exit_confirm = (int)k_gtmain_str_confirm_exit_champ;
    (tune_pit_items + PIT_ROW_START)->data = k_gtmain_pit_str_start_race;
    tune_pit_items[PIT_ROW_GRID].data = k_gtmain_pit_str_check_grid;
    help[4] = k_gtmain_jp_help_exit_race;
    *help = k_gtmain_jp_help_start_race;
    mode = *(char *)&g_gtmain_pit_menu_status;
    help[3] = (char *)k_gtmain_jp_help_check_grid;
    if (mode == 0) {
        pit_screen->title = k_gtmain_jp_qualify_pit_title;
        tune_details_screen.title = k_gtmain_jp_qualify_entry_title;
        *(int *)&g_gtmain_pit_choice_start_confirm = (int)k_gtmain_str_confirm_start_qualify;
        *(int *)&g_gtmain_pit_choice_exit_confirm = (int)k_gtmain_str_confirm_skip_qualify;
        (tune_pit_items + PIT_ROW_START)->data = k_gtmain_str_pit_start_qualify;
        tune_pit_items[PIT_ROW_GRID].data = k_gtmain_pit_str_entry_list;
        help[4] = (char *)k_gtmain_jp_help_skip_qualify;
        *help = k_gtmain_jp_help_start_qualify;
        help[3] = k_gtmain_jp_help_entry_list;
    }
#endif
    flags = tune_pit_items[PIT_ROW_TUNE_FILE].flags;
    event_kind = *(unsigned char *)&g_gtmain_active_event_kind;
    kept = flags & 0x3f;
    tune_pit_items[PIT_ROW_TUNE_FILE].flags = kept;
    series_class = *(unsigned char *)&g_gtmain_active_series_or_license_class;
    if (((unsigned char)((event_kind ^ 3) == 0) & (unsigned char)((series_class ^ 4) == 0)) != 0) {
        tune_pit_items[PIT_ROW_TUNE_FILE].flags = (char)(kept | 0x40);
    }
    menu_bgm_play(0x10);
    scroll_menu_reset_gtmain(&tune_pit_menu);
    return 0;
}

/* Tune details screen input: a button press closes the screen. */

int tune_details_input(void)
{
    struct InputState *input = (struct InputState *)g_gtmain_menu_runner_ptr;
    int result = 0;
    menu_bgm_poll();
    if (input->active != 0) {
        if ((input->pressed & 0xff0f) != 0) {
            menu_play_sfx(MENU_SFX_BACK);
            result = 1;
        }
    }
    return result;
}

typedef union PitMenuPt {
    struct PitMenuPtXY {
        short x, y;
    } s;
    int w;
} Pt;

typedef struct PitMenuSeg {
    Pt v[2];
} Seg;


struct DynoCurve;
void format_power(char *text, int value, char *suffix);

static __inline__ void tune_details_tint_player_car(int car, int color)
{
#if GT_LOCALE_WEST
    if (car == 0) {
        font_set_tint(menu_palette_color(7, color));
    }
#else
    (void)car;
    (void)color;
#endif
}

static __inline__ char *tune_details_points_fmt(void)
{
#if GT_LOCALE_WEST
    return g_gtmain_loc_string_block + 0xc24;
#else
    return k_gtmain_fmt_points;
#endif
}

static __inline__ char *tune_details_power_unit(void)
{
#if GT_LOCALE_WEST
    return g_gtmain_loc_string_block + 0xc1e;
#else
    return g_gtmain_unit_power_ps;
#endif
}

static __inline__ void tune_details_format_weight(char *buf, short raw_weight)
{
#if GT_LOCALE_US
    int weight = raw_weight;
    if (g_gtmain_us_language_index == 0) {
        weight = weight * 22046 / 10000;
    }
    format_power(buf, weight, g_gtmain_loc_string_block + 0xc21);
#elif GT_LOCALE_EU
    int weight = raw_weight;
    if (*(unsigned char *)&g_gtmain_eu_language_index == 0) {
        weight = weight * 22046 / 10000;
    }
    format_power(buf, weight, g_gtmain_loc_string_block + 0xc21);
#else
    format_power(buf, raw_weight, k_gtmain_unit_weight_kg);
#endif
}

void tune_details_row_draw(int ot, int x, int y, int color, int car, int rank)
{
    int work1[16];
    unsigned short work2[56];
    char buf[32];
    Seg line;
    Seg seg;
    struct TuneDetailsCarRec {
        unsigned char before_weight[90];
        short weight;
        unsigned char before_drivetrain[46];
        unsigned char drivetrain;
        unsigned char tail[247];
    } *rec;
    int icon;
    char *name;
    int i;
    short sx0;
    short sy;
    short sx1;
    int one;
    int w;

    rec = (void *)(g_gtmain_car_specs + car * 386);
    icon = car_name_by_index((unsigned short)g_gtmain_race_entries[car].id);
    name = k_gtmain_drivetrain_label_table[rec->drivetrain];
    sx0 = x + 24;
    sy = y + 25;
    sx1 = x + 343;
    seg.v[0].s.x = sx0;
    seg.v[0].s.y = sy;
    seg.v[1].s.x = sx1;
    seg.v[1].s.y = sy;
    line = seg;
    draw_rect_outline((unsigned int *)ot, (unsigned int *)line.v, menu_palette_color(5, color << 1) | 0x2000000);
    font_set_face(RACE_FONT_12);
    buf[0] = rank + '1';
    buf[1] = '.';
    buf[2] = 0;
    if (*(char *)&g_gtmain_pit_menu_status == 0) {
        font_set_tint(menu_palette_color(6, color));
    } else {
        i = rank;
        if (i >= 4) {
            i = 3;
        }
        font_set_tint(menu_palette_color(k_gtmain_podium_rank_color_table[i][blink_phase[0] & 3], color));
    }
    one = 1;
    draw_text_fixed_pitch(ot, x, y + 4, buf, 8, one);
    font_set_tint(menu_gray_color(color));
    tune_details_tint_player_car(car, color);
    draw_spaced_text(ot, x + 24, y - 1, icon, 0);
    crt_sprintf_gtos_alias(buf, tune_details_points_fmt(), g_gtmain_champ_points[car]);
    w = crt_strlen(buf) * 8 - 266;
    draw_text_fixed_pitch(ot, x - w, y + 4, buf, 8, 2);
    font_set_face(RACE_FONT_8);
    font_set_tint(menu_palette_color(0, color));
    draw_text_fixed_pitch(ot, x + TUNE_PIT_CAR_NAME_X_OFF, y + 16, name, 8, one);
    format_power(buf, car_measure_dyno(rec, work1, work2), tune_details_power_unit());
    draw_text_fixed_pitch(ot, x + 88, y + 16, buf, 8, one);
    tune_details_format_weight(buf, rec->weight);
    draw_text_fixed_pitch(ot, x + TUNE_PIT_WEIGHT_X_OFF, y + 16, buf, 8, one);
}

/* Tune details screen: draws the six entry rows, in grid order once the grid is set. */

int tune_details_draw(int ot, int x, int y, int state, int shade)
{
    int row_y;
    int row;
    int entry;
    struct RaceEntry *entries;

    entries = g_gtmain_race_entries;
    row = 0;
    row_y = 0x30;
    do {
        entry = row;
        if (*(char *)&g_gtmain_pit_menu_status != 0) {
            entry = 0;
            for (; entry < 6; ++entry) {
                if ((unsigned char)entries[entry].grid_slot == row)
                    break;
            }
        }
        tune_details_row_draw(ot, x + 0x20, y + row_y, shade >> 1, entry, row);
        ++row;
        row_y += 0x1a;
    } while (row < 6);
    return 0;
}
