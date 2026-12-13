#include "menu_scroll.h"
#include "gt_crt.h"
#include "gtmain_internal.h"
#include "race_font.h"
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_str_try_session[];
extern char k_gtmain_fmt_decimal[];
#endif

char k_gtmain_license_tier_icon_tim[288] = {
#include "content/gtmain_license_tier_icon_tim.inc"
};
struct SessionTierIcon {
    unsigned short tpage, pad;
    unsigned char u, v;
    unsigned short clut;
    unsigned short w, h;
    unsigned short draw_w, draw_h;
};

#define SESSION_TIER_ICONS k_gtmain_license_tier_icons

struct SessionTierIcon SESSION_TIER_ICONS[4] = {
    { 25, 0, 0, 0, 0x4025, 16, 16, 16, 16 },
    { 25, 0, 0, 0, 0x4065, 16, 16, 16, 16 },
    { 25, 0, 0, 0, 0x40a5, 16, 16, 16, 16 },
    { 25, 0, 0, 0, 0x40e5, 16, 16, 16, 16 },
};

struct SessionMenuItem { int flags; char *label; };
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_menu_start[], g_gtmain_str_menu_records[], g_tune_empty[], g_rpl_lbl_4[];
struct SessionMenuItem g_gtmain_license_session_items[6] = {
    { 0x000c, g_gtmain_str_menu_records + 0x14 }, { 0x040c, g_gtmain_str_menu_start + 9 }, { 0x0008, g_tune_empty },
    { 0x050d, g_gtmain_str_menu_records + 0x22 }, { 0x170c, g_gtmain_str_menu_records + 8 }, { 0x160c, g_rpl_lbl_4 },
};
#else
extern char k_gtmain_str_menu_replay[], k_gtmain_str_try_again[], g_tune_empty[];
extern char k_gtmain_str_save_replay[], k_gtmain_str_records_ellipsis[], g_rpl_lbl_4[];
struct SessionMenuItem g_gtmain_license_session_items[6] = {
    { 0x000c, k_gtmain_str_menu_replay }, { 0x040c, k_gtmain_str_try_again }, { 0x0008, g_tune_empty },
    { 0x050d, k_gtmain_str_save_replay }, { 0x170c, k_gtmain_str_records_ellipsis }, { 0x160c, g_rpl_lbl_4 },
};
#endif
extern signed char g_gtmain_license_award_status;
extern signed char g_gtmain_license_current_test_idx;
extern signed char g_gtmain_license_next_test_idx;
extern signed char g_gtmain_license_unlocked_count;
asm("\t.extern\tg_gtmain_quick_menu_show_car_flag, 1\n");
struct ScrollMenu g_gtmain_license_session_menu = {
    6, 0, 6, 13, (struct ScrollMenuItem *)g_gtmain_license_session_items, 1, 13, 5, 1, 0, 0, 0,
};
int license_group_test_count(void);
int license_earlier_tests_passed(void);
void menu_bgm_play(int song_id);
void menu_bgm_stop(void);
void scroll_menu_set_selected(struct ScrollMenu *menu, int selected);
void tim_upload_image(int *tim, int clut_xy, int clut_wh, int pixel_xy, int pixel_wh, int pixels_first);

struct LicenseBadgeRect { short x0, y0, x1, y1; } __attribute__((aligned(4)));
unsigned char *license_group_ranks(void);
int menu_gray_color(int level);
struct TextureSprite;
void draw_sprite(struct TextureSprite *sprite, unsigned int *ot, int x, int y, int shade_arg);
void font_set_face(int font);
void font_set_mode(int mode);
void font_set_tint(unsigned int rgb);
int font_string_width(int font, char *s);
int font_print_string(int ot, int x, int y, int text);
void *draw_rect_outline(void *ot, const void *rect, unsigned int color);
#ifndef VERSION_EU
void draw_license_test_badge(int ot, int x, int y, int col, int n)
{
    char buf[2];
    struct LicenseBadgeRect r;
    struct LicenseBadgeRect t;
    int c;
    short left, top, right, bottom;

    buf[0] = 0;
    buf[1] = 0;
    draw_sprite(&SESSION_TIER_ICONS[license_group_ranks()[n]], ot, x - 8, y + 10, col);
    left = x - 9;
    top = y + 9;
    right = x + 8;
    bottom = y + 26;
    t.x0 = left;
    t.y0 = top;
    t.x1 = right;
    t.y1 = bottom;
    r = t;
    c = (col >> 2) & 0xff;
    draw_rect_outline(ot, &r, c | c << 8 | c << 16);
    font_set_tint(menu_gray_color(col >> 1));
    font_set_face(RACE_FONT_8);
    font_set_mode(0);
    buf[0] = n + '1';
    font_print_string(ot, x - (font_string_width(2, buf) >> 1), y, buf);
}
#endif

extern char g_gtmain_quick_menu_state[];
int license_test_names(void);
int menu_palette_color(int index, int level);
int menu_pulse_channel(int channel, int scale);
int kanji_string_width(int str);
void draw_license_header(void *ot, int x, int y, int alpha);
void draw_full_screen_image(int ot, int x, int y, int red, int green, int blue);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
int font_text_width_spaced(int face, char *text, int spacing);
void draw_arrow_right(int ot, int x, int y, int color);
void draw_arrow_left(int ot, int x, int y, int color);
void scroll_menu_draw(int ot, void *m, int x, int y, int state, int bright, int record_layout, void *layout);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);

void draw_license_test_badge_eu(void *draw, int x, int y, int style, int index);

int license_menu_draw(int ot, int x, int y, int input, int alpha)
{
    char text[256];
    struct LicenseBadgeRect box, corners;
    int *sessions = (int *)license_test_names();
    int active = 1;
    int color = menu_palette_color(0, alpha);
    int session;
    int gray;
    int i, dx;
    int n;
    int width;
    const char *label;
    struct LicenseBadgeState {
        char before_session[11];
        signed char session;
        signed char session_count;
        signed char badge_count;
    } *state;
    signed char count;

    draw_license_header(ot, x, y, alpha);
    font_set_face(RACE_FONT_12);
    font_set_mode(0);
    font_set_tint(menu_palette_color(6, alpha >> 1));
    session = g_gtmain_active_round_or_license_test;
#if defined(VERSION_US) || defined(VERSION_EU)
    crt_sprintf_gtos_alias(text, g_gtmain_str_results_title + 0x2df, session + 1);
#else
    crt_sprintf_gtos_alias(text, k_gtmain_fmt_session_num, session + 1);
#endif
    i = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
    width = kanji_string_width(sessions[session]);
#else
    width = kanji_string_width(sessions[session]);
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
    draw_kanji_string(ot, (x + 160) - (width >> 1), y + 40, sessions[session]);
#else
    draw_kanji_string(ot, (x + 160) - (width >> 1), y + 44, sessions[session]);
#endif
    {
        short left = x, top = y + 42, right = x + 319, bottom = y + 57;
        corners.x0 = left;
        corners.y0 = top;
        corners.x1 = right;
        corners.y1 = bottom;
        box = corners;
    }
    gray = (alpha >> 3) & 255;
    draw_rect_poly(ot, &box, gray | gray << 8 | ((alpha >> 2) & 255) << 16);
    state = (struct LicenseBadgeState *)g_gtmain_quick_menu_state;
    count = state->badge_count;
    n = count;
    {
    int half;
    int on;
    int label_x, label_y;
    if (i < n) {
        dx = 0;
        do {
            int center = count * 12 - 168;
#ifdef VERSION_EU
            draw_license_test_badge_eu(ot, dx - center, y + 62, alpha, i);
#else
            draw_license_test_badge(ot, dx - center, y + 62, alpha, i);
#endif
            i++;
            count = state->badge_count;
            dx += 24;
        } while (i < count);
    }
    font_set_face(RACE_FONT_12);
    half = alpha >> 1;
    on = g_gtmain_license_session_menu.selected == 2;
    active = on;
    session = state->session;
    font_set_tint(menu_gray_color(half));
#if defined(VERSION_US) || defined(VERSION_EU)
    label = g_gtmain_str_results_title + 0x2c8;
#else
    label = k_gtmain_str_try_session;
#endif
    width = font_text_width_spaced(2, label, 0);
    label_x = x + 72;
    label_y = y + 132;
    draw_spaced_text(ot, label_x, label_y, label, 0);
    {
        int show = blink_on != 0;
        show &= on;
        if (show) {
            int end_x = x + 72 + width;
            draw_arrow_left(ot, end_x - 9, y + 140, color);
            draw_arrow_right(ot, end_x + 19, y + 140, color);
        }
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    crt_sprintf_gtos_alias(text, label + 20, session + 1);
#else
    crt_sprintf_gtos_alias(text, k_gtmain_fmt_decimal, session + 1);
#endif
    font_set_tint(menu_gray_color(half));
    if (active) {
        on = 0;
        font_set_tint(menu_gray_color(menu_pulse_channel(PULSE_CH_R, half)));
    }
    draw_spaced_text(ot, x + 72 + width, label_y, text, 0);
#if defined(VERSION_US) || defined(VERSION_EU)
    font_set_face(RACE_FONT_8);
    font_set_tint(menu_palette_color(6, half));
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
    kanji_string_width(sessions[session]);
    draw_kanji_string(ot, x + 80, y + 149, sessions[session]);
#else
    kanji_string_width(sessions[session]);
    draw_kanji_string(ot, x + 96, y + 149, sessions[session]);
#endif
    color = menu_palette_color(4, alpha);
    corners.y0 = y + 162;
    corners.x1 = x + 391;
    corners.y1 = y + 162;
    corners.x0 = label_x;
    box = corners;
    draw_rect_poly(ot + 4, &box, color);
    {
        short left = x + 52, top = y + 142, right = x + 62, bottom = y + 152;
        corners.x0 = left;
        corners.y0 = top;
        corners.x1 = right;
        corners.y1 = bottom;
        box = corners;
    }
    draw_rect_poly(ot + 4, &box, color);
    scroll_menu_height(&g_gtmain_license_session_menu);
    scroll_menu_draw((int)ot, &g_gtmain_license_session_menu, label_x, y + 96, input, alpha, 0, 0);
    alpha = half;
    draw_full_screen_image(ot + 8000, x, y, alpha, alpha, alpha);
    }
    return 0;
}

int license_menu_init(void)
{
    int n;
    int sel;

    tim_upload_image(k_gtmain_license_tier_icon_tim, 0x1000250, -1, 0x1000240, -1, 1);
    n = license_group_test_count();
    g_gtmain_quick_menu_show_car_flag = n;
    if (license_earlier_tests_passed() == 0) {
        n--;
    }
    g_gtmain_license_unlocked_count = n;
    sel = g_gtmain_license_current_test_idx + 1;
    if (sel >= n) {
        sel = n - 1;
    }
    g_gtmain_license_next_test_idx = sel;
    scroll_menu_reset_gtmain(&g_gtmain_license_session_menu);
#if defined(VERSION_US) || defined(VERSION_EU)
    if (g_gtmain_license_award_status == 0) {
        scroll_menu_set_selected(&g_gtmain_license_session_menu, 1);
    }
#endif
    menu_bgm_stop();
    menu_bgm_play(22);
    return 0;
}
