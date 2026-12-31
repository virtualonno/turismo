#include "font/font_glyph.h"
#include "gt_config.h"
#include "gt_crt.h"
#include "result_menu.h"
#include "ui/scroll_menu.h"
#include "../gtmain_internal.h"
#include "race/race_decls.h"
#include "../gtmain_data_externs.h"

/* Results screens: starts the results music, track 16 or 18 by mode, new
   record and rank. */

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

signed char record_time_colors[4] = GTMAIN_RECORD_TIME_COLORS_INIT;
signed char record_caption_colors[4] = GTMAIN_RECORD_CAPTION_COLORS_INIT;

#if GT_LOCALE_WEST
#define RESULT_TIME_X(x) ((x) + 8)
#define RESULT_DRAW_LAP_LABEL(ot, x, y, lbl, width) \
    draw_spaced_text((ot), (x) - 63, (y), (int)(lbl), 0); \
    (width) = font_text_width_spaced(2, (int)(lbl), 0) - 60
#define RESULT_DRAW_LAP_DIGIT(ot, x, y, d) draw_spaced_text((ot), (x), (y), (int)(d), 0)
#else
#define RESULT_TIME_X(x) (x)
#define RESULT_DRAW_LAP_LABEL(ot, x, y, lbl, width) \
    font_print_string((ot), (x) - 60, (y), (int)(lbl)); \
    (width) = font_string_width(FONT_FACE_12, (lbl)) - 57
#define RESULT_DRAW_LAP_DIGIT(ot, x, y, d) font_print_string((ot), (x), (y), (int)(d))
#endif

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
        font_set_tint(menu_palette_color(record_caption_colors[GTMAIN_RESULT_LAP_COLOR_INDEX], brightness));
        draw_spaced_text(ot, x + 92, y, (int)GTMAIN_RESULT_RECORD_CAPTION, 0);
        color = menu_palette_color(record_time_colors[GTMAIN_RESULT_LAP_COLOR_INDEX], brightness);
    } else {
        color = menu_gray_color(brightness);
    }
    font_set_tint(color);
    if (alternate)
        draw_spaced_text(ot, RESULT_TIME_X(x), y, (int)text, 0);
    else
        draw_time(ot, RESULT_TIME_X(x), y, (unsigned char *)text);
    if (lap >= 0) {
        lapLabel = GTMAIN_RESULT_LAP_CAPTION;
        RESULT_DRAW_LAP_LABEL(ot, x, y, lapLabel, labelWidth);
        x += labelWidth;
        crt_sprintf_gtos_alias(number, "%d", lap);
        for (i = 0; number[i] != '\0'; ) {
            digit[0] = number[i];
            RESULT_DRAW_LAP_DIGIT(ot, x, y, digit);
            i++;
            x += 8;
        }
    }
}

/*
 * Draws text in a palette colour, brightening and sliding 144 px left into place
 * over its first 6 frames.
 */
void draw_text_slide_in_fast(int ctx, int x, int y, char *text, int brightness, int frames, int color)
{
    int remaining;
    int slid_x;
    int rgb;

    remaining = frames;
    if (remaining > 6) {
        remaining = 6;
    }
    remaining = 6 - remaining;
    slid_x = x + remaining * 24;
    rgb = menu_palette_color(color, (brightness - brightness * remaining / 6) >> 1);
    font_set_tint(rgb);
#if GT_LOCALE_WEST
    draw_spaced_text(ctx, slid_x, y, text, 0);
#else
    font_print_string(ctx, slid_x, y, text);
#endif
}

void result_animate(void)
{
    if (RESULT_MENU.lap_slide > 0) {
        RESULT_MENU.lap_slide--;
    }
    if (RESULT_MENU.total_slide > 0) {
        RESULT_MENU.total_slide--;
    }
    RESULT_MENU.color_cycle = (RESULT_MENU.color_cycle + 1) & 3;
}

/* Menu layout lookup: an item's y and alpha in a layout list ended by a
   negative index. */
int menu_layout_find(ScrollMenuLayout *layout, int item, int *alpha)
{
    int i = 0;
    while (layout->idx[i] >= 0) {
        if (item == layout->idx[i]) {
            *alpha = layout->alpha[i];
            return layout->y[i];
        }
        i++;
    }
    return -256;
}
