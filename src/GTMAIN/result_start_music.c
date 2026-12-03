#include "result_menu.h"
#include "gt_crt.h"
/* Results screens: starts the results music, track 16 or 18 by mode, new
   record and rank. */
void menu_bgm_play(int);

enum {
    RESULT_MUSIC_ARCADE_TT = 0,
    RESULT_MUSIC_ARCADE_RACE = 1,
    RESULT_MUSIC_SPEED_400M = 3,
    RESULT_MUSIC_SPEED_1000M = 4,
    RESULT_MUSIC_GT_TT = 5,
    RESULT_MUSIC_HIFI_RACE = 6,
    RESULT_MUSIC_SPOT_TT = 7,
    RESULT_MUSIC_FREE_RUN = 8
};

void result_start_music(int mode)
{
    struct ResultMenu *menu = &RESULT_MENU;
    int track = 18;

    switch (mode) {
    case RESULT_MUSIC_ARCADE_TT: case RESULT_MUSIC_ARCADE_RACE: case RESULT_MUSIC_GT_TT: case RESULT_MUSIC_HIFI_RACE: case RESULT_MUSIC_SPOT_TT: case RESULT_MUSIC_FREE_RUN:
        if (menu->new_record == 0)
            track = 16;
        break;
    case RESULT_MUSIC_SPEED_400M: case RESULT_MUSIC_SPEED_1000M:
        if (menu->rank < 0)
            track = 16;
        break;
    }
    menu_bgm_play(track);
}

/* Results screens: turns the previewed car a step each frame. */
void result_spin_car(void)
{
    short yaw = RESULT_MENU.car_yaw + 10;
    RESULT_MENU.car_yaw = yaw;
    if (yaw >= 4096) {
        RESULT_MENU.car_yaw = yaw - 4096;
    }
}

#if defined(VERSION_US) || defined(VERSION_EU)
signed char record_time_colors[4] = { 22, 0, 22, 0 };
signed char record_caption_colors[4] = { 5, 7, 5, 7 };
#else
signed char record_time_colors[4] = { 0, 0, 2, 3 };
signed char record_caption_colors[4] = { 5, 5, 6, 6 };
extern signed char g_gtmain_result_lap_color_index;
extern const char k_gtmain_str_lap[];
extern const char k_gtmain_str_new_record[];
#endif
int menu_palette_color_gtmain(int, int);
int menu_gray_color(int);
int draw_spaced_text(int, int, int, int, int);
void draw_time(int, int, int, const char *);
void font_set_tint(unsigned int);
int font_string_width(int, const char *);
int font_print_string(int, int, int, int);

#if defined(VERSION_US)
extern signed char g_gtmain_us_result_lap_color_index;
extern const char g_gtmain_us_str_lap_caption[];
extern const char g_gtmain_us_str_new_record_caption[];
#define lapColorIndex g_gtmain_us_result_lap_color_index
#define lapCaption g_gtmain_us_str_lap_caption
#define recordCaption g_gtmain_us_str_new_record_caption
#elif defined(VERSION_EU)
extern signed char g_gtmain_eu_result_lap_color_index;
extern const char g_gtmain_eu_str_lap_caption[];
extern const char g_gtmain_eu_str_new_record_caption[];
#define lapColorIndex g_gtmain_eu_result_lap_color_index
#define lapCaption g_gtmain_eu_str_lap_caption
#define recordCaption g_gtmain_eu_str_new_record_caption
#else
#define lapColorIndex g_gtmain_result_lap_color_index
#define lapCaption k_gtmain_str_lap
#define recordCaption k_gtmain_str_new_record
#endif
int font_text_width_spaced_gtos_us(int, int, int);

void result_draw_time_row(int ot, int x, int y, const char *text, int fade, int slide,
                   int record, int lap, int alternate)
{
    char number[16];
    char digit[2] = { 0, 0 };
    int brightness, color, i, labelWidth;
    const char *lapLabel;

    x += slide * 24;
    brightness = (fade - fade * slide / 6) >> 1;
    if (record) {
        font_set_tint(menu_palette_color_gtmain(record_caption_colors[lapColorIndex], brightness));
        draw_spaced_text(ot, x + 92, y, (int)recordCaption, 0);
        color = menu_palette_color_gtmain(record_time_colors[lapColorIndex], brightness);
    } else {
        color = menu_gray_color(brightness);
    }
    font_set_tint(color);
#if defined(VERSION_US) || defined(VERSION_EU)
    if (alternate)
        draw_spaced_text(ot, x + 8, y, (int)text, 0);
    else
        draw_time(ot, x + 8, y, text);
#else
    if (alternate)
        draw_spaced_text(ot, x, y, (int)text, 0);
    else
        draw_time(ot, x, y, text);
#endif
    if (lap >= 0) {
        lapLabel = lapCaption;
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_spaced_text(ot, x - 63, y, (int)lapLabel, 0);
        labelWidth = font_text_width_spaced_gtos_us(2, (int)lapLabel, 0) - 60;
#else
        font_print_string(ot, x - 60, y, (int)lapLabel);
        labelWidth = font_string_width(2, lapLabel) - 57;
#endif
        x += labelWidth;
        crt_sprintf_gtos_alias(number, "%d", lap);
        for (i = 0; number[i] != '\0'; ) {
            digit[0] = number[i];
#if defined(VERSION_US) || defined(VERSION_EU)
            draw_spaced_text(ot, x, y, (int)digit, 0);
#else
            font_print_string(ot, x, y, (int)digit);
#endif
            i++;
            x += 8;
        }
    }
}
