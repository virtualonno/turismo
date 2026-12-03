#include "race_ctrl.h"
#include "gtmain_internal.h"
#include "race_font.h"
#include "race_labels.h"
#include "total_time.h"
#include "lap_time_list.h"
#include "license_description.h"
#include "gt_crt.h"
#include "license_test_info.h"

extern struct RaceResultLabel g_gtmain_license_test_result_label;
extern struct RaceResultLabel g_gtmain_press_any_button_label;
extern struct RaceResultLabel g_gtmain_license_pass_fail_labels[];
void font_set_face(int font);
void font_set_tint(unsigned int rgb);
int font_print_string(int ot, int x, int y, int text);
char *format_race_time(char *buf, unsigned int time_ms);
#ifdef VERSION_WEST
int font_string_width(int font, char *s);
#endif

int draw_license_result_screen(void)
{
    struct RaceResultLabel *label;
    int ot;
    char buf[32];
#if defined(VERSION_US) || defined(VERSION_EU)
    int w;
#endif

    label = g_gtmain_license_pass_fail_labels;
    if (g_gtmain_license_test_outcome != 1) {
        label++;
    }
    ot = g_gtmain_ot_cur_prio2_hud;
    draw_license_title(ot);
    draw_license_examination(ot);
    font_set_face(RACE_FONT_12);
    font_set_tint(0x808080);
    font_print_string(ot, g_gtmain_license_test_result_label.x, 0x40, g_gtmain_license_test_result_label.text);
    if (g_gtmain_race_ctrl_state.time < 3600000) {
        format_race_time(buf, g_gtmain_race_ctrl_state.time);
#ifdef VERSION_WEST
        w = font_string_width(2, buf);
        font_print_string(ot, (320 - w) >> 1, 0x90, buf);
#else
        font_print_string(ot, 0x5e, 0x90, "Time");
        font_print_string(ot, 0x9e, 0x90, buf);
#endif
    }
    font_print_string(ot, g_gtmain_press_any_button_label.x, 0xd1, g_gtmain_press_any_button_label.text);
    font_set_face(RACE_FONT_24);
    font_print_string(ot, label->x, 0x60, label->text);
    return draw_license_header_bars(ot);
}

extern void *g_gtmain_ot_cur_prio2_hud;
extern char g_gtmain_car_slots[];
void draw_meter(int ctx, int x, int y, char *car);
void draw_lap_time_banner(void);
struct BannerRenderCtx;
void draw_race_status_banner(int ot, int y, struct BannerRenderCtx *context);
void draw_race_title_countdown(int ot, int y, int caption);

void draw_license_test_hud(void)
{
    int ot;
    int v2;

    ot = (int)g_gtmain_ot_cur_prio2_hud;
    draw_race_title_countdown(ot, 0x44, -1);
#ifdef VERSION_EU
    draw_total_time(ot, 0x10, 0x08);
    draw_lap_time_list(ot, 0x10, 0x1e);
#else
    draw_total_time(ot, 0x10, 0x10);
    draw_lap_time_list(ot, 0x10, 0x26);
#endif
    draw_lap_time_banner();
    v2 = (int)g_gtmain_car_slots;
#ifdef VERSION_EU
    draw_meter(ot, 0xee, 0x9e, v2);
#else
    draw_meter(ot, 0xee, 0x96, v2);
#endif
    draw_race_status_banner(ot, 0x44, v2);
}

enum {
    LIC_HUD_PHASE_DESC = 1,
    LIC_HUD_PHASE_TRANS_SELECT = 2,
    LIC_HUD_PHASE_RESULT = 4
};

void draw_license_overlay(void)
{
    int phase;

    phase = *(short *)&g_gtmain_finish_phase;
    switch (phase) {
    case LIC_HUD_PHASE_DESC:
        draw_license_test_description();
        break;
    case LIC_HUD_PHASE_TRANS_SELECT:
        draw_license_transmission_select();
        break;
    case LIC_HUD_PHASE_RESULT:
        draw_license_result_screen();
        break;
    default:
        draw_license_test_hud();
        break;
    }
}

struct LicenseProgress {
    unsigned char rank[24];
    unsigned char entry[3][8][8][28];
    unsigned char pad[0x2B4C];
    unsigned char group;
};

extern struct LicenseProgress g_gtmain_license_progress;

#if defined(VERSION_US) || defined(VERSION_EU)
extern char *g_gtmain_lic_desc_ptrs[];
char **g_gtmain_license_title_ptrs[3] = {
    &g_gtmain_lic_desc_ptrs[0], &g_gtmain_lic_desc_ptrs[9], &g_gtmain_lic_desc_ptrs[18],
};
extern const char g_lic_class_ia[4], g_lic_class_a[4], g_lic_class_b[4];
short description_panel_rect[4] = { 8, 56, 312, 204 };
const char *k_gtmain_license_class_codes[3] = { g_lic_class_b, g_lic_class_a, g_lic_class_ia };

/* License menu display rectangles and class rank ranges. */
short g_gtmain_license_hdr_bar_rect[4] = { 0, 0, 320, 28 };
short g_gtmain_license_subhdr_rect[4] = { 0, 28, 320, 48 };
short g_gtmain_license_footer_rect[4] = { 0, 216, 320, 240 };
short g_gtmain_license_divider_line[4] = { 0, 41, 320, 41 };
short g_gtmain_license_at_btn_rect[4] = { 64, 209, 160, 225 };
short g_gtmain_license_mt_btn_rect[4] = { 160, 209, 256, 225 };

unsigned char g_gtmain_license_rank_base_idx[4] = { 0, 8, 16, 0 };
unsigned char g_gtmain_license_class_test_cnt[4] = { 8, 8, 8, 0 };
#else
extern const char g_lic_class_ia[4], g_lic_class_a[4], g_lic_class_b[4];
const char *k_gtmain_license_class_codes[3] = { g_lic_class_b, g_lic_class_a, g_lic_class_ia };
char g_gtmain_jp_license_title_buf[16] = "License IA-9";
char g_gtmain_jp_license_exam_label[20] = "License Examination";

short g_gtmain_license_hdr_bar_rect[4] = { 0, 0, 320, 28 };
short g_gtmain_license_subhdr_rect[4] = { 0, 28, 320, 48 };
short g_gtmain_license_footer_rect[4] = { 0, 216, 320, 240 };
short g_gtmain_license_divider_line[4] = { 0, 41, 320, 41 };
short g_gtmain_license_at_btn_rect[4] = { 64, 209, 160, 225 };
short g_gtmain_license_mt_btn_rect[4] = { 160, 209, 256, 225 };

unsigned char g_gtmain_license_rank_base_idx[4] = { 0, 8, 16, 0 };
unsigned char g_gtmain_license_class_test_cnt[4] = { 8, 8, 8, 0 };
#endif

int license_group_test_count(void)
{
    return g_gtmain_license_class_test_cnt[g_gtmain_license_progress.group];
}

unsigned char *license_group_ranks(void)
{
    unsigned char *p = g_gtmain_license_progress.rank;
    return p + g_gtmain_license_rank_base_idx[g_gtmain_license_progress.group];
}

unsigned char *current_license_time_targets(void)
{
    return g_gtmain_license_progress.entry[g_gtmain_license_progress.group][g_gtmain_active_round_or_license_test][0];
}

int license_group_completion_masks(void)
{
    unsigned char *entries;
    int nonzero_mask;
    int rank3_mask;
    int i;

    entries = (unsigned char *)license_group_ranks();
    rank3_mask = 0;
    nonzero_mask = 0;
    for (i = 0; i < 8; i++, entries++) {
        int value = *entries;
        int bit = 1 << i;

        if (value != 0) {
            if (value == 3) {
                rank3_mask |= bit;
            }
            nonzero_mask |= bit;
        }
    }
    return nonzero_mask | (rank3_mask << 16);
}

int license_earlier_tests_passed(void)
{
    unsigned char *medals = license_group_ranks();
    int count = license_group_test_count();
    int i;
    for (i = 0; i < count - 1; i++) {
        if (medals[i] == 0) {
            return 0;
        }
    }
    return 1;
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern char **g_gtmain_license_title_ptrs[3];
#else
extern const char **g_gtmain_license_title_ptrs[3];
#endif

int license_test_names(void)
{
    return (int)g_gtmain_license_title_ptrs[g_gtmain_active_series_or_license_class];
}

#if defined(VERSION_US) || defined(VERSION_EU)
const char g_lic_class_ia[4] = "IA";
const char g_lic_class_a[4] = "A";
const char g_lic_class_b[4] = "B";
#endif
extern const char *k_gtmain_license_class_codes[3];

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_license_title_buf[];
extern char g_gtmain_str_license_prefix[];
#else
extern char g_gtmain_jp_license_title_buf[16];
asm("\t.extern\tg_gtmain_jp_license_title_buf, 16\n");
#endif

void license_set_title(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    crt_sprintf_gtos_alias(g_gtmain_license_title_buf, "%s/%s-%d", g_gtmain_str_license_prefix, k_gtmain_license_class_codes[g_gtmain_active_series_or_license_class], g_gtmain_active_round_or_license_test + 1);
    set_race_title_text((int)g_gtmain_license_title_buf);
#else
    crt_sprintf_gtos_alias(g_gtmain_jp_license_title_buf, "License %s-%d", k_gtmain_license_class_codes[g_gtmain_active_series_or_license_class], g_gtmain_active_round_or_license_test + 1);
    set_race_title_text((int)g_gtmain_jp_license_title_buf);
#endif
}

/* Car, course and run settings for the selected license test. */


extern unsigned char current_course;
extern short g_gtmain_player_car_entry;
extern unsigned char g_gtmain_player_car_color;
extern unsigned char g_gtmain_player_car_option_b3;
extern unsigned char g_gtmain_player_car_option_b4;
extern unsigned char g_gtmain_player_car_option_b5;
extern unsigned char g_gtmain_configured_car_count;
extern char g_gtmain_car_param_db_buf[];
extern short g_gtmain_race_lap_limit;

void init_license_test(void)
{
    struct LicenseTestInfo *test = current_license_test();
    int car_code = (int)test->car;
    current_course = find_course_by_name((int)test->course);
    g_gtmain_player_car_entry = find_car_index_by_code(car_code);
    g_gtmain_player_car_color = 0;
    g_gtmain_player_car_option_b3 = 0;
    g_gtmain_player_car_option_b4 = 0;
    g_gtmain_player_car_option_b5 = 0;
    g_gtmain_configured_car_count = 1;
    reset_loaded_course();
    init_race_car_specs(g_gtmain_car_param_db_buf, 1, 4, 3);
    license_set_title();
    if (test->mode == 4) {
        g_gtmain_race_lap_limit = 5;
    } else {
        g_gtmain_race_lap_limit = 1;
    }
}
