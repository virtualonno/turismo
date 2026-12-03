#include "menu_scroll.h"
#include "tune_setting.h"
#include "gtmain_internal.h"
#include "choice.h"
#include "menu_input.h"
#include "gt_crt.h"
#include "race_entry.h"
#include "race_font.h"

void scroll_menu_draw(int ot, void *m, int x, int y, int state, int bright, int record_layout, void *layout);
void choice_draw(unsigned int *ot, Choice *choice, int x, int y, int fade, int highlight, int from_left, int below);

struct GTScreenDescriptor;
extern struct GTScreenDescriptor g_gtmain_menu_exit_screen_desc;
extern char g_gtmain_entry_grid_screen_desc[];
void choice_open_first(Choice *choice);
void choice_open_second(Choice *choice);
int choice_input(Choice *choice, unsigned short *pad);

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_tune_transmission[];
extern char g_gtmain_str_tune_at[];
extern char g_gtmain_str_tune_mt[];
extern char g_gtmain_str_start_qualify_prompt[];
extern char g_gtmain_str_pit_choice_yes[];
extern char g_gtmain_str_pit_choice_no[];
extern char g_gtmain_str_skip_qualify_prompt[];
extern char g_gtmain_str_tune_file_title[];
#else
extern char k_gtmain_str_transmission[];
extern char k_gtmain_str_gearbox_at[];
extern char k_gtmain_str_gearbox_mt[];
extern char k_gtmain_str_confirm_start_qualify[];
extern char k_gtmain_str_yes[];
extern char k_gtmain_str_no[];
extern char k_gtmain_str_confirm_skip_qualify[];
extern char k_gtmain_jp_machine_setting_title[];
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
struct MenuChoice g_gtmain_pit_choice_transmission = { { g_gtmain_str_tune_transmission, g_gtmain_str_tune_at, g_gtmain_str_tune_mt } };
struct MenuChoice g_gtmain_pit_choice_start_confirm = { { g_gtmain_str_start_qualify_prompt, g_gtmain_str_pit_choice_yes, g_gtmain_str_pit_choice_no } };
struct MenuChoice g_gtmain_pit_choice_exit_confirm = { { g_gtmain_str_skip_qualify_prompt, g_gtmain_str_pit_choice_yes, g_gtmain_str_pit_choice_no } };
#else
struct MenuChoice g_gtmain_pit_choice_transmission = { { k_gtmain_str_transmission, k_gtmain_str_gearbox_at, k_gtmain_str_gearbox_mt } };
struct MenuChoice g_gtmain_pit_choice_start_confirm = { { k_gtmain_str_confirm_start_qualify, k_gtmain_str_yes, k_gtmain_str_no } };
struct MenuChoice g_gtmain_pit_choice_exit_confirm = { { k_gtmain_str_confirm_skip_qualify, k_gtmain_str_yes, k_gtmain_str_no } };
#endif

struct MenuScreen g_gtmain_tune_file_screen_desc = {
    0x200,
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_str_tune_file_title,
#else
    k_gtmain_jp_machine_setting_title,
#endif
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
#if defined(VERSION_US) || defined(VERSION_EU)
    PIT_ROW_TRANSMISSION = 1,
    PIT_ROW_TUNE_FILE = 2,
#else
    PIT_ROW_TUNE_FILE = 1,
    PIT_ROW_TRANSMISSION = 2,
#endif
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
                menu_play_sfx(3);
                *(char *)&g_gtmain_tune_submenu_state = TUNE_PIT_MAIN;
            } else if (r != SCROLL_MENU_NONE) {
                menu_play_sfx(4);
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
                menu_play_sfx(3);
                *(char *)&g_gtmain_tune_submenu_state = TUNE_PIT_MAIN;
            } else if (r != SCROLL_MENU_NONE) {
                if (r == 0) {
                    *(char *)&g_gtmain_pit_menu_status = -1;
                    menu_play_sfx(4);
                    menu_stack_push(&g_gtmain_menu_exit_screen_desc);
                    ret = 3;
                } else {
                    *(char *)&g_gtmain_tune_submenu_state = TUNE_PIT_MAIN;
                    menu_play_sfx(5);
                }
            }
            break;
        case TUNE_PIT_START_CONFIRM:
            r = choice_input(&g_gtmain_pit_choice_start_confirm, p + 2);
            if (r == SCROLL_MENU_CANCEL) {
                menu_play_sfx(3);
                *(char *)&g_gtmain_tune_submenu_state = TUNE_PIT_MAIN;
            } else if (r != SCROLL_MENU_NONE) {
                if (r != 0) {
                    *(char *)&g_gtmain_tune_submenu_state = TUNE_PIT_MAIN;
                    menu_play_sfx(5);
                } else {
                    menu_play_sfx(5);
                    choice_open_first(&g_gtmain_pit_choice_transmission);
                    *(char *)&g_gtmain_tune_submenu_state = TUNE_PIT_TRANS_BEFORE_START;
                }
            }
            break;
        case TUNE_PIT_MAIN:
        default:
            switch (scroll_menu_input(&tune_pit_menu, (unsigned short *)(p + 2))) {
            case PIT_ROW_TUNE_FILE:
                menu_play_sfx(4);
                menu_stack_push(&g_gtmain_tune_file_screen_desc);
                ret = 3;
                break;
            case PIT_ROW_START:
                *(char *)&g_gtmain_tune_submenu_state = TUNE_PIT_START_CONFIRM;
                menu_play_sfx(5);
                choice_open_second(&g_gtmain_pit_choice_start_confirm);
                break;
            case PIT_ROW_TRANSMISSION:
                menu_play_sfx(5);
                *(char *)&g_gtmain_tune_submenu_state = TUNE_PIT_TRANS_ONLY;
                choice_open_first(&g_gtmain_pit_choice_transmission);
                break;
            case PIT_ROW_GRID:
                menu_play_sfx(4);
                menu_stack_push((struct GTScreenDescriptor *)g_gtmain_entry_grid_screen_desc);
                ret = 3;
                break;
            case PIT_ROW_EXIT:
            case SCROLL_MENU_CANCEL:
                *(char *)&g_gtmain_tune_submenu_state = TUNE_PIT_EXIT_CONFIRM;
                menu_play_sfx(5);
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
        tune_help_text_draw(ot, tune_pit_help[((char *)&tune_pit_menu)[1]], x, y, shade);
        break;
    }
    draw_car_course_names(ot, x, y, shade);
    return 0;
}

/* Tune pit menu init: qualifying or race wording for its rows, help and prompts. */

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_jp_help_start_race[];
#endif
extern char k_gtmain_jp_qualify_entry_title[];
extern char k_gtmain_jp_race_grid_title[];
extern char k_gtmain_jp_qualify_pit_title[];
extern char k_gtmain_jp_race_pit_title[];
extern char k_gtmain_jp_help_start_qualify[];
extern char k_gtmain_jp_help_skip_qualify[];
extern char k_gtmain_jp_help_exit_race[];
extern char k_gtmain_jp_help_entry_list[];
extern char k_gtmain_jp_help_check_grid[];
extern int g_gtmain_pit_menu_start_label_ptr;
extern unsigned char g_gtmain_pit_menu_setting_row_flags;
extern int g_gtmain_pit_menu_grid_label_ptr;
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_pitmenu_locale_text_bank[];
#endif

extern int g_gtmain_pit_menu_grid_help_ptr;
extern int g_gtmain_pit_menu_exit_help_ptr;
extern int g_gtmain_pit_screen_title_ptr;
extern struct MenuChoice g_gtmain_pit_choice_start_confirm;
extern struct MenuChoice g_gtmain_pit_choice_exit_confirm;
extern int g_gtmain_entry_grid_title_ptr;
void scroll_menu_reset_gtmain(struct ScrollMenu *menu);

extern char k_gtmain_pit_str_entry_list[];
extern char k_gtmain_str_pit_start_qualify[];
extern char k_gtmain_pit_str_check_grid[];
extern char k_gtmain_pit_str_start_race[];
extern char k_gtmain_str_confirm_exit_champ[];
extern char k_gtmain_str_confirm_start_race[];

int tune_pit_init(void)
{
    char **help;
    int mode;
    unsigned char flags;
    unsigned char v4;
    int kept;
    unsigned char v6;

    help = tune_pit_help;
    *(char *)&g_gtmain_tune_mc_reload_pending = 0;
    *(char *)&g_gtmain_tune_submenu_state = 0;
    tune_car_info_init();
    set_part_masks();
#if defined(VERSION_US) || defined(VERSION_EU)
    g_gtmain_pit_screen_title_ptr = (int)(g_gtmain_pitmenu_locale_text_bank + 0x43);
    g_gtmain_entry_grid_title_ptr = (int)(g_gtmain_pitmenu_locale_text_bank + 0x12);
    *(int *)&g_gtmain_pit_choice_start_confirm = (int)(g_gtmain_str_start_qualify_prompt + 0x1c);
    *(int *)&g_gtmain_pit_choice_exit_confirm = (int)(g_gtmain_str_start_qualify_prompt + 0x57);
    g_gtmain_pit_menu_start_label_ptr = (int)(g_gtmain_str_start_qualify_prompt + 0x151);
    g_gtmain_pit_menu_grid_label_ptr = (int)(g_gtmain_str_start_qualify_prompt + 0x18f);
    g_gtmain_pit_menu_exit_help_ptr = (int)(g_gtmain_pitmenu_locale_text_bank + 0x414);
    *help = g_gtmain_pitmenu_locale_text_bank + 0x3b0;
    mode = *(char *)&g_gtmain_pit_menu_status;
    g_gtmain_pit_menu_grid_help_ptr = (int)(g_gtmain_pitmenu_locale_text_bank + 0x442);
    if (mode == 0) {
        g_gtmain_pit_screen_title_ptr = (int)(g_gtmain_pitmenu_locale_text_bank + 0x26);
        g_gtmain_entry_grid_title_ptr = (int)g_gtmain_pitmenu_locale_text_bank;
        *(int *)&g_gtmain_pit_choice_start_confirm = (int)g_gtmain_str_start_qualify_prompt;
        *(int *)&g_gtmain_pit_choice_exit_confirm = (int)(g_gtmain_str_start_qualify_prompt + 0x3b);
        g_gtmain_pit_menu_start_label_ptr = (int)(g_gtmain_str_start_qualify_prompt + 0x137);
        g_gtmain_pit_menu_grid_label_ptr = (int)(g_gtmain_str_start_qualify_prompt + 0x17a);
        g_gtmain_pit_menu_exit_help_ptr = (int)(g_gtmain_pitmenu_locale_text_bank + 0x3f9);
        *help = g_gtmain_pitmenu_locale_text_bank + 0x3a0;
        g_gtmain_pit_menu_grid_help_ptr = (int)(g_gtmain_pitmenu_locale_text_bank + 0x428);
    }
#else
    g_gtmain_pit_screen_title_ptr = (int)k_gtmain_jp_race_pit_title;
    g_gtmain_entry_grid_title_ptr = (int)k_gtmain_jp_race_grid_title;
    *(int *)&g_gtmain_pit_choice_start_confirm = (int)k_gtmain_str_confirm_start_race;
    *(int *)&g_gtmain_pit_choice_exit_confirm = (int)k_gtmain_str_confirm_exit_champ;
    g_gtmain_pit_menu_start_label_ptr = (int)k_gtmain_pit_str_start_race;
    g_gtmain_pit_menu_grid_label_ptr = (int)k_gtmain_pit_str_check_grid;
    g_gtmain_pit_menu_exit_help_ptr = (int)k_gtmain_jp_help_exit_race;
    *help = k_gtmain_jp_help_start_race;
    mode = *(char *)&g_gtmain_pit_menu_status;
    g_gtmain_pit_menu_grid_help_ptr = (int)k_gtmain_jp_help_check_grid;
    if (mode == 0) {
        g_gtmain_pit_screen_title_ptr = (int)k_gtmain_jp_qualify_pit_title;
        g_gtmain_entry_grid_title_ptr = (int)k_gtmain_jp_qualify_entry_title;
        *(int *)&g_gtmain_pit_choice_start_confirm = (int)k_gtmain_str_confirm_start_qualify;
        *(int *)&g_gtmain_pit_choice_exit_confirm = (int)k_gtmain_str_confirm_skip_qualify;
        g_gtmain_pit_menu_start_label_ptr = (int)k_gtmain_str_pit_start_qualify;
        g_gtmain_pit_menu_grid_label_ptr = (int)k_gtmain_pit_str_entry_list;
        g_gtmain_pit_menu_exit_help_ptr = (int)k_gtmain_jp_help_skip_qualify;
        *help = k_gtmain_jp_help_start_qualify;
        g_gtmain_pit_menu_grid_help_ptr = (int)k_gtmain_jp_help_entry_list;
    }
#endif
    flags = g_gtmain_pit_menu_setting_row_flags;
    v4 = *(unsigned char *)&g_gtmain_active_event_kind;
    kept = flags & 0x3f;
    g_gtmain_pit_menu_setting_row_flags = kept;
    v6 = *(unsigned char *)&g_gtmain_active_series_or_license_class;
    if (((unsigned char)((v4 ^ 3) == 0) & (unsigned char)((v6 ^ 4) == 0)) != 0) {
        g_gtmain_pit_menu_setting_row_flags = (char)(kept | 0x40);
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
            menu_play_sfx(2);
            result = 1;
        }
    }
    return result;
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_unit_weight_kg[];
#endif
typedef union {
    struct {
        short x, y;
    } s;
    int w;
#if defined(VERSION_US) || defined(VERSION_EU)
    int weight;
#endif
} Pt;

typedef struct {
    Pt v[2];
} Seg;

extern char *k_gtmain_drivetrain_label_table[];
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_loc_string_block[];
#ifdef VERSION_US
extern unsigned char g_gtmain_us_language_index;
#else
extern int g_gtmain_eu_language_index;
#endif
#endif

int menu_palette_color(int index, int level);
int menu_gray_color(int level);
void font_set_face(int font);
void font_set_tint(unsigned int rgb);
int car_name_by_index(int car_index);
void *draw_rect_outline(void *ot, const void *rect, unsigned int color);
struct DynoCurve;
int car_measure_dyno(void *spec, void *chart, struct DynoCurve *curve);
void draw_text_fixed_pitch(int ot, int x, int y, char *str, int pitch, int font);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_fmt_points[];
#endif
void format_power(char *text, int value, char *suffix);
void tune_details_row_draw(int ot, int x, int y, int color, int car, int rank)
{
    int work1[16];
    unsigned short work2[56];
    char buf[32];
    Seg line;
    Seg seg;
    struct {
        unsigned char before_weight[90];
        short weight;
        unsigned char before_drivetrain[46];
        unsigned char drivetrain;
        unsigned char tail[247];
    } *rec;
    int icon;
    char *name;
    int c;
    int i;
    short sx0;
    short sy;
    short sx1;
    int one;
    int w;
#if defined(VERSION_US) || defined(VERSION_EU)
    int weight;
#endif

    rec = (void *)(g_gtmain_car_specs + car * 386);
    icon = car_name_by_index(*(unsigned short *)((char *)g_gtmain_race_entries + car * 76));
    name = k_gtmain_drivetrain_label_table[rec->drivetrain];
    sx0 = x + 24;
    sy = y + 25;
    sx1 = x + 343;
#if defined(VERSION_US) || defined(VERSION_EU)
    __asm__ ("" : "=r" (sx1) : "0" (sx1));
    __asm__ ("" : "=r" (sx0) : "0" (sx0));
    __asm__ ("" : "=r" (sy) : "0" (sy));
#endif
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
        c = 6;
    } else {
        i = rank;
        if (i >= 4) {
            i = 3;
        }
        c = k_gtmain_podium_rank_color_table[i][blink_phase[0] & 3];
    }
#if !defined(VERSION_US) && !defined(VERSION_EU)
    /* kept: boosts c allocation priority in JP build to preserve register assignment across the call */
    __asm__ ("" : "=r" (c) : "0" (c));
    __asm__ ("" : "=r" (c) : "0" (c));
#endif
    font_set_tint(menu_palette_color(c, color));
    one = 1;
    draw_text_fixed_pitch(ot, x, y + 4, buf, 8, one);
    font_set_tint(menu_gray_color(color));
#if defined(VERSION_US) || defined(VERSION_EU)
    if (car == 0) {
        font_set_tint(menu_palette_color(7, color));
    }
#endif
    draw_spaced_text(ot, x + 24, y - 1, icon, 0);
#if defined(VERSION_US) || defined(VERSION_EU)
    crt_sprintf_gtos_alias(buf, g_gtmain_loc_string_block + 0xc24, g_gtmain_champ_points[car]);
#else
    crt_sprintf_gtos_alias(buf, k_gtmain_fmt_points, g_gtmain_champ_points[car]);
#endif
    w = crt_strlen(buf) * 8 - 266;
    draw_text_fixed_pitch(ot, x - w, y + 4, buf, 8, 2);
    font_set_face(RACE_FONT_8);
    font_set_tint(menu_palette_color(0, color));
#if defined(VERSION_US) || defined(VERSION_EU)
    draw_text_fixed_pitch(ot, x + 32, y + 16, name, 8, one);
#else
    draw_text_fixed_pitch(ot, x + 48, y + 16, name, 8, one);
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
    format_power(buf, car_measure_dyno(rec, work1, work2), g_gtmain_loc_string_block + 0xc1e);
#else
    format_power(buf, car_measure_dyno(rec, work1, work2), g_gtmain_unit_power_ps);
#endif
    draw_text_fixed_pitch(ot, x + 88, y + 16, buf, 8, one);
#if defined(VERSION_US) || defined(VERSION_EU)
    weight = rec->weight;
#ifdef VERSION_US
    if (g_gtmain_us_language_index == 0)
#else
    if (*(unsigned char *)&g_gtmain_eu_language_index == 0)
#endif
    {
        weight = weight * 22046 / 10000;
    }
    format_power(buf, weight, g_gtmain_loc_string_block + 0xc21);
#else
    format_power(buf, rec->weight, k_gtmain_unit_weight_kg);
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
    draw_text_fixed_pitch(ot, x + 152, y + 16, buf, 8, one);
#else
    draw_text_fixed_pitch(ot, x + 144, y + 16, buf, 8, one);
#endif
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
