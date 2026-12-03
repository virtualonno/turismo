#include "course_data.h"
#include "license_test_info.h"
#include "race_camera.h"
#include "race_ctrl.h"
#include "race_font.h"
#include "gtmain_internal.h"

#if defined(VERSION_US) || defined(VERSION_EU)
extern short description_panel_rect[4];
#else
short description_panel_rect[4] = { 8, 56, 312, 198 };
#endif
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);
void *add_tpage_prim(unsigned int *ot, unsigned short tpage);

void shade_description_panel(int ot)
{
    draw_rect_poly((unsigned int *)ot, (unsigned int *)description_panel_rect, 0x2000000);
    add_tpage_prim((unsigned int *)ot, 0x200);
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_gtmain_jp_license_title_buf[];
#endif
void font_set_face(int font);
void font_set_tint(unsigned int rgb);
int font_print_string(int ot, int x, int y, int text);

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_license_title_buf[];
#endif

void draw_license_title(int ot)
{
    font_set_face(RACE_FONT_24);
    font_set_tint(0x808080);
#if defined(VERSION_US) || defined(VERSION_EU)
    font_print_string(ot, 0x10, 0x11, (int)g_gtmain_license_title_buf);
#else
    font_print_string(ot, 0x10, 0x10, (int)g_gtmain_jp_license_title_buf);
#endif
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_gtmain_jp_license_exam_label[];
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
int font_string_width(int font, char *s);
#endif

#if defined(VERSION_US)
extern char g_gtmain_us_str_license_test[];
#elif defined(VERSION_EU)
extern char g_gtmain_eu_str_license_test[];
#endif

void draw_license_examination(int ot)
{
#if defined(VERSION_US)
    int width;

    width = font_string_width(1, g_gtmain_us_str_license_test);
    font_set_face(RACE_FONT_8);
    font_set_tint(0x808080);
    font_print_string(ot, 304 - width, 0x20, (int)g_gtmain_us_str_license_test);
#elif defined(VERSION_EU)
    int width;

    width = font_string_width(1, g_gtmain_eu_str_license_test);
    font_set_face(RACE_FONT_8);
    font_set_tint(0x808080);
    font_print_string(ot, 304 - width, 0x20, (int)g_gtmain_eu_str_license_test);
#else
    font_set_face(RACE_FONT_8);
    font_set_tint(0x808080);
    font_print_string(ot, 0xa0, 0x20, (int)g_gtmain_jp_license_exam_label);
#endif
}

/* Box coordinates are x0, y0, x1, y1. */
void draw_transmission_box(unsigned int *ot, unsigned int color, const char *label,
                           const short box[4], int x);

extern short g_gtmain_license_hdr_bar_rect[4], g_gtmain_license_subhdr_rect[4], g_gtmain_license_footer_rect[4], g_gtmain_license_divider_line[4];
void *draw_line_f2(unsigned int *ot, unsigned int *coords, unsigned int color);

int draw_license_header_bars(int ot)
{
    draw_line_f2(ot, (int)g_gtmain_license_divider_line, 0xff);
    draw_rect_poly(ot, (int)g_gtmain_license_hdr_bar_rect, 0xaa162c);
    draw_rect_poly(ot, (int)g_gtmain_license_subhdr_rect, 0);
    return draw_rect_poly(ot, (int)g_gtmain_license_footer_rect, 0);
}

/* AT and MT boxes on the license test screen. */

void *draw_rect_outline(void *ot, const void *rect, unsigned int color);

enum { TRANSMISSION_BOX_FONT = 1 };

void draw_transmission_box(unsigned int *ot, unsigned int color, const char *label,
                           const short box[4], int x)
{
    int space;

    font_set_face(TRANSMISSION_BOX_FONT);
    font_set_tint(0x808080);
    space = 0x60 - font_string_width(TRANSMISSION_BOX_FONT, (char *)label);
    font_print_string((int)ot, x + space / 2, 0xd5, (int)label);
    draw_rect_outline(ot, (unsigned int *)box, 0x404040);
    draw_rect_poly(ot, (unsigned int *)box, color);
}

#if defined(VERSION_US) || defined(VERSION_EU)
char g_gtmain_default_steer_axis_cal[4] = { (char)128, 37, 120, 0 };
char g_gtmain_default_pedal_axis_cal[4] = { 0, (char)255, 0, 0 };
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
unsigned char g_gtmain_license_ui_phase = 0;
#else
extern unsigned char g_gtmain_license_ui_phase;
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
signed char license_scroll_reverse = 0;
signed char license_scroll_repeat = 0;
asm("\t.globl g_gtmain_license_ui_choice\n"
    "g_gtmain_license_ui_choice = license_scroll_reverse\n");
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
signed char g_gtmain_license_desc_scroll_row = 0;
#else
extern signed char g_gtmain_license_desc_scroll_row;
asm("\t.extern\tg_gtmain_license_ui_phase, 1\n"
    "\t.extern\tg_gtmain_license_desc_scroll_row, 1\n");
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
#define SCROLL_STEP 12
#else
#define SCROLL_STEP 18
#endif

extern signed char g_gtmain_license_ui_choice;
extern short g_gtmain_license_at_btn_rect[4], g_gtmain_license_mt_btn_rect[4];

void init_glyph_cache(void);
int license_cursor_colour(int code);
void draw_description_panel(int ot, int text);
void font_set_mode(int mode);

void draw_license_briefing_screen(int ot, int at_label, int mt_label, int desc_text)
{
    int left;
    int right;
    int swap_color;

#if !defined(VERSION_US) && !defined(VERSION_EU)
    init_glyph_cache();
#endif
    left = license_cursor_colour(0);
    right = 0;
    if (g_gtmain_license_ui_choice != 0) {
        swap_color = left;
        left = right;
        right = swap_color;
    }
    draw_transmission_box((unsigned int *)ot, left, (const char *)at_label, g_gtmain_license_at_btn_rect, 64);
    draw_transmission_box((unsigned int *)ot, right, (const char *)mt_label, g_gtmain_license_mt_btn_rect, 160);
    draw_description_panel(ot, desc_text);
    shade_description_panel(ot);
    font_set_mode(2);
    draw_license_title(ot);
    draw_license_examination(ot);
    font_set_mode(0);
    draw_license_header_bars(ot);
}

void update_license_scroll(void)
{
    int vel = g_gtmain_license_desc_scroll_vel;
    int pos = g_gtmain_license_desc_scroll_subpx;
    int n = g_gtmain_license_desc_scroll_row;

    pos += vel;
    if (pos >= SCROLL_STEP) {
        pos = 0;
        vel = 0;
        n++;
    }
    if (pos <= -SCROLL_STEP) {
        pos = 0;
        vel = 0;
        n--;
    }
    g_gtmain_license_desc_scroll_vel = vel;
    g_gtmain_license_desc_scroll_subpx = pos;
    g_gtmain_license_desc_scroll_row = n;
}

void tick_license_cursor_blink(void)
{
    g_gtmain_license_ui_phase++;
}

#ifdef VERSION_WEST
int license_description_scroll_limit(int desc_id)
{
    int limit;

    limit = draw_description_text(desc_id, 0, 0, 0) - 0xb;
    if (limit < 0) {
        limit = 0;
    }
    return limit;
}
#else
int license_description_scroll_limit(int *lines)
{
    int n = 0;
    while (*lines != 0) {
        lines++;
        n++;
    }
    n -= 7;
    if (n < 0) {
        n = 0;
    }
    return n;
}
#endif

int license_cursor_colour(int code)
{
    unsigned int count = g_gtmain_license_ui_phase;
    unsigned int level = count & 7;
    if (count & 8) {
        level ^= 7;
    }
    level <<= 5;
    return (code << 24) | ((level & 0xff) | ((level & 0xff) << 8));
}

extern unsigned short g_gtmain_p1_pad_held;
extern signed char g_gtmain_license_desc_scroll_max;

int license_screen_input(void)
{
    unsigned short pressed;
    int choice;
    unsigned short held;
    int count;
    tick_license_cursor_blink();
    update_license_scroll();
    pressed = g_gtmain_p1_pad_pressed;
    choice = g_gtmain_license_ui_choice;
    held = g_gtmain_p1_pad_held;
    count = license_scroll_repeat;
    if (pressed & 0x80) {
        play_race_sfx(0);
        g_gtmain_license_ui_phase = 7;
        choice--;
        if (choice == -1) {
            choice = count - 1;
        }
    }
    if (pressed & 0x20) {
        play_race_sfx(0);
        g_gtmain_license_ui_phase = 7;
        choice++;
        if (choice >= count) {
            choice = 0;
        }
    }
    g_gtmain_license_ui_choice = choice;
    if (g_gtmain_license_desc_scroll_vel == 0) {
        if (held & 0x10) {
            if (g_gtmain_license_desc_scroll_row != 0) {
                g_gtmain_license_desc_scroll_vel = -3;
            }
        } else if (held & 0x40) {
            if (g_gtmain_license_desc_scroll_row < g_gtmain_license_desc_scroll_max) {
                g_gtmain_license_desc_scroll_vel = 3;
            }
        }
    }
    if (pressed & 0x6000) {
        play_race_sfx(4);
        return 1;
    }
    return 0;
}

extern struct LicenseTestInfo *k_gtmain_license_test_tables[3];

struct LicenseTestInfo *current_license_test(void)
{
    int test = g_gtmain_active_round_or_license_test;

    /* byte-scaled stride preserves exact 24-byte shift-add addressing */
    return (struct LicenseTestInfo *)(test * 24 + (int)k_gtmain_license_test_tables[g_gtmain_active_series_or_license_class]);
}

extern char g_gtmain_car_slots[];
extern char g_gtmain_p1_camera_state[];
extern short g_gtmain_finish_phase;
extern char g_gtmain_pause_active;
extern signed char g_gtmain_license_test_outcome;
extern short g_gtmain_race_lap_limit;
void camera_set_mode(void *, RaceCamera *, unsigned int);

enum {
    LIC_START_FINISH_NONE = 0
};

enum {
    LIC_START_MODE_STOP_ZONE = 1,
    LIC_START_MODE_LAPS = 3,
    LIC_START_MODE_SECTORS = 4
};

void start_license_test(void)
{
    unsigned char *car = g_gtmain_car_slots;
    int mode;
    int target, limit;
    g_gtmain_finish_phase = LIC_START_FINISH_NONE;
    camera_set_mode(car, g_gtmain_p1_camera_state, CAMERA_MODE_CAR);
    g_gtmain_pause_active = 0;
    mode = current_license_test()->mode;
    limit = 0;
    g_gtmain_license_test_outcome = 0;
    target = 0;
    switch (mode) {
    case LIC_START_MODE_STOP_ZONE:
        target = g_gtmain_course_data_ptr->gap_points[0];
        limit = g_gtmain_course_data_ptr->gap_points[1];
        break;
    case LIC_START_MODE_LAPS:
        target = g_gtmain_race_lap_limit;
        limit = 150;
        break;
    case LIC_START_MODE_SECTORS:
        target = 5;
        break;
    }
    race_ctrl_init(mode, (CarPhys *)(car + 40), target, limit);
}

#if defined(VERSION_US) || defined(VERSION_EU)
signed char license_scroll_max = 0;
asm("\t.globl g_gtmain_license_desc_scroll_max\ng_gtmain_license_desc_scroll_max = license_scroll_max\n");
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
signed char g_gtmain_license_desc_scroll_subpx = 0;
signed char g_gtmain_license_desc_scroll_vel = 0;
#else
extern signed char g_gtmain_license_desc_scroll_subpx;
extern signed char g_gtmain_license_desc_scroll_vel;
asm("\t.extern\tg_gtmain_license_desc_scroll_vel, 1\n");
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
signed char license_result = 0;
int license_result_medal = 0;
asm("\t.globl g_gtmain_license_test_outcome\ng_gtmain_license_test_outcome = license_result\n"
    "\t.globl g_gtmain_license_test_trophy\ng_gtmain_license_test_trophy = license_result_medal\n");
#endif

void reset_license_scroll(void)
{
    g_gtmain_license_desc_scroll_row = 0;
    g_gtmain_license_desc_scroll_subpx = 0;
    g_gtmain_license_desc_scroll_vel = 0;
}
