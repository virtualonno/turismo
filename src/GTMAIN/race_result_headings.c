#include "gt_crt.h"
#include "gtmain_internal.h"

/* Fills the race-result headings: the session, the car name and the course
   name without its "ARCADE " or "2P " prefix. */
#include <strings.h>

extern char *g_gtmain_ordinal_suffix_table[];
extern int g_gtmain_result_session_heading_ptr[];
extern int g_gtmain_car0_model_id;
#if defined(VERSION_US) || defined(VERSION_EU)
extern char session_text[];
#endif
void set_race_result_headings(int session)
{
    char *course_name;
#if !defined(VERSION_US) && !defined(VERSION_EU)
    char **tab;
#endif

    course_name = (char *)course_name_by_index(current_course);
    if (strncmp(course_name, "ARCADE ", 7) == 0) {
        course_name += 7;
    } else if (strncmp(course_name, "2P ", 3) == 0) {
        course_name += 3;
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    crt_sprintf_gtos_alias(g_gtmain_result_session_heading_ptr[0], "%s %s", g_gtmain_ordinal_suffix_table[session], session_text);
#else
    tab = g_gtmain_ordinal_suffix_table;
    crt_sprintf_gtos_alias(g_gtmain_result_session_heading_ptr[0], "%d%s Session", session + 1, *(session < 3 ? &tab[session] : &tab[3]));
#endif
    crt_strcpy(g_gtmain_result_session_heading_ptr[18], car_name_by_index(g_gtmain_car0_model_id));
    crt_strcpy(g_gtmain_result_session_heading_ptr[2], course_name);
}

extern int g_gtmain_result_course_heading_ptr;

int set_race_title_text(int title)
{
    return crt_strcpy(g_gtmain_result_course_heading_ptr, title);
}

#include "race_timing.h"
#include "gtmain_internal.h"
#include "race_labels.h"
#include "race_font.h"

extern struct RaceResultLabel g_gtmain_track_banner_labels[];
void font_set_face(int font);
void font_set_tint(unsigned int rgb);
int font_print_string(int ot, int x, int y, int text);

typedef struct BannerRenderCtx {
    unsigned char pad[0x7d4];
    unsigned char type;
} RenderContext;

#if defined(VERSION_US) || defined(VERSION_EU)
extern short g_gtmain_finish_phase;
#endif

enum {
    STATUS_BANNER_PHASE_RUNNING = 0
};

enum {
    STATUS_BANNER_WRONG_WAY = 1,
    STATUS_BANNER_CAUTION = 4,
    STATUS_BANNER_PIT_IN = 5,
    STATUS_BANNER_PIT_OUT = 6,
    STATUS_BANNER_FINAL_LAP = 11
};

void draw_race_status_banner(int ot, int y, RenderContext *context)
{
    int index;
    int color;
    int offset;

#if defined(VERSION_US) || defined(VERSION_EU)
    if (g_gtmain_finish_phase != STATUS_BANNER_PHASE_RUNNING)
        return;
#endif
    color = 0x808080;
    index = -1;
    switch (context->type) {
    case STATUS_BANNER_WRONG_WAY:
        color = 0x80;
        index = 4;
        break;
    case STATUS_BANNER_FINAL_LAP:
        color = 0x808080;
        index = 5;
        break;
    case STATUS_BANNER_CAUTION:
        color = 0x8080;
        index = 6;
        break;
    case STATUS_BANNER_PIT_IN:
        color = 0x8000;
        index = 7;
        break;
    case STATUS_BANNER_PIT_OUT:
        color = 0x8000;
        index = 8;
        break;
    }
    if (index >= 0) {
        font_set_face(RACE_FONT_12);
        font_set_tint(color);
        offset = index * 8;
        font_print_string(ot, *(short *)((char *)g_gtmain_track_banner_labels + offset), y,
                     *(int *)((char *)&g_gtmain_track_banner_text_base + offset));
#if defined(VERSION_US) || defined(VERSION_EU)
        hide_lap_checkpoint_time();
#endif
    }
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
#include "gt_crt.h"
#include "gtmain_internal.h"
#include "race_font.h"

extern char *g_gtmain_ordinal_suffix_table[];
const char g_gtmain_decimal_format[4] = "%d";
void font_set_face(int font);
void font_set_tint(unsigned int rgb);
int font_print_string(int ot, int x, int y, int text);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);

/* Draws a car's race position: the rank (car +0x6c9, 1-based) in font 3,
   its ordinal suffix in font 2, and the box behind them. */
void draw_race_position(int ot, int x, int y, short *box, char *car)
{
    int position;
    int suffix;
    char text[32];

    position = car[0x6c9];
    if (position >= 4) {
        suffix = 4;
    } else {
        suffix = position;
    }
    if (position == 0) {
        suffix = 1;
    }
    font_set_tint(0x4080);
    font_set_face(RACE_FONT_12);
    font_print_string(ot, x + 16, y + 7, g_gtmain_ordinal_suffix_table[suffix - 1]);
    crt_sprintf_gtos_alias(text, g_gtmain_decimal_format, position);
    font_set_face(RACE_FONT_24);
    font_print_string(ot, x + 3, y, text);
    draw_rect_poly(ot, box, 0);
}

/* The race position box of a one-player race, and the boxes split_hud draws for each player of a
   split-screen race. */

static short k_gtmain_hud_pos_rect_1p[4] = { 64, 16, 98, 40 };
short k_gtmain_split_hud_p2_pos_rect[4] = { 64, 16, 98, 40 };
short k_gtmain_split_hud_p1_pos_rect[4] = { 64, 4, 98, 28 };

void draw_player_race_position(int ot, int car, int unused)
{
    unsigned char kind;

    kind = *(unsigned char *)&g_gtmain_active_event_kind;
    if (kind != 1 && (kind != 3 || *(unsigned char *)&g_gtmain_active_stage_phase != 2)) {
        draw_race_position(ot, 0x40, 0x10, (int)k_gtmain_hud_pos_rect_1p, car);
    }
}
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
#include "race_font.h"
extern char *g_gtmain_ordinal_suffix_table[];
void font_set_face(int font);
void font_set_tint(unsigned int rgb);
int font_print_string(int ot, int x, int y, int text);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);

void draw_race_position(int ot, int x, int y, short *box, char *car)
{
    int position;
    char *ordinal;
    char text[2];

    position = car[0x6c9];
    if (position != 0) {
        position -= 1;
    }
    ordinal = g_gtmain_ordinal_suffix_table[position];
    text[0] = position + '1';
    text[1] = 0;
    font_set_tint(0x4080);
    font_set_face(RACE_FONT_24);
    font_print_string(ot, x + 3, y, text);
    font_set_face(RACE_FONT_12);
    font_print_string(ot, x + 16, y + 7, ordinal + 1);
    draw_rect_poly(ot, box, 0);
}
#ifdef VERSION_EU

#endif

#ifdef VERSION_US
/* Player's race position box, left out in time trial and in the championship's test run. */
#include "game_mode.h"

short k_gtmain_us_hud_pos_rects[12] = { 64, 16, 98, 40, 64, 16, 98, 40, 64, 4, 98, 28 };
extern unsigned char g_gtmain_active_event_kind;
extern int g_gtmain_active_stage_phase;
void draw_race_position(int ot, int x, int y, short *box, char *car);

void draw_player_race_position_us(int ot, int car, int unused)
{
    unsigned char mode;

    mode = g_gtmain_active_event_kind;
    if (mode != GAME_MODE_TIME_TRIAL && (mode != GAME_MODE_CHAMPIONSHIP || *(unsigned char *)&g_gtmain_active_stage_phase != 2)) {
        draw_race_position(ot, 0x40, 0x10, (int)k_gtmain_us_hud_pos_rects, car);
    }
}
#endif

#ifdef VERSION_US
asm("\t.globl k_gtmain_us_split_hud_p2_pos_rect\nk_gtmain_us_split_hud_p2_pos_rect = k_gtmain_us_hud_pos_rects + 8\n"
    "\t.globl k_gtmain_us_split_hud_p1_pos_rect\nk_gtmain_us_split_hud_p1_pos_rect = k_gtmain_us_hud_pos_rects + 16\n");
#endif

#ifdef VERSION_EU
/* Player's race position box, left out in time trial and in the championship's test run. */
#include "game_mode.h"

short g_gtmain_eu_hud_pos_rects[12] = { 64, 8, 98, 32, 64, 8, 98, 32, 64, 4, 98, 28 };
extern unsigned char g_gtmain_active_event_kind;
extern int g_gtmain_active_stage_phase;
void draw_race_position(int ot, int x, int y, short *box, char *car);

void draw_player_race_position_eu(int ot, int car, int unused)
{
    unsigned char mode;

    mode = g_gtmain_active_event_kind;
    if (mode != GAME_MODE_TIME_TRIAL && (mode != GAME_MODE_CHAMPIONSHIP || *(unsigned char *)&g_gtmain_active_stage_phase != 2)) {
        draw_race_position(ot, 0x40, 8, (int)g_gtmain_eu_hud_pos_rects, car);
    }
}
#endif

#ifdef VERSION_EU
asm("\t.globl g_gtmain_eu_split_p1_pos_rect\ng_gtmain_eu_split_p1_pos_rect = g_gtmain_eu_hud_pos_rects + 8\n"
    "\t.globl g_gtmain_eu_split_p2_pos_rect\ng_gtmain_eu_split_p2_pos_rect = g_gtmain_eu_hud_pos_rects + 16\n");
#endif
#endif

#include "car_physics.h"
#include "gt_crt.h"
#include "race_font.h"

extern short g_gtmain_race_lap_limit;
#if defined(VERSION_US) || defined(VERSION_EU)
extern char k_gtmain_hud_lap_label[];
#else
const char k_gtmain_hud_lap_label[4] = "LAP";
#endif
void font_set_tint(unsigned int rgb);
void font_set_face(int font);
void font_printf(int ot, int x, int y, char *fmt, ...);
int font_print_string(int ot, int x, int y, int text);

void draw_lap_counter(void *ot, int x, int y, CarSlot *car)
{
    char buf[32];
    int lap = car->phys.lap;
    int total;
    if (lap <= 0) {
        lap = 1;
    }
    total = (g_gtmain_race_lap_limit > 0) ? g_gtmain_race_lap_limit : lap;
    if (lap > total) {
        lap = total;
    }
    if (lap >= 100) {
        lap = 99;
    }
    if (total >= 100) {
        total = 99;
    }
    font_set_tint(16512);
    font_set_face(RACE_FONT_8);
#if defined(VERSION_US) || defined(VERSION_EU)
    font_print_string(ot, x, y, k_gtmain_hud_lap_label);
#else
    font_printf(ot, x, y, k_gtmain_hud_lap_label);
#endif
    crt_sprintf_gtos_alias(buf, "%d/%d", lap, total);
    font_set_face(RACE_FONT_12);
    font_print_string(ot, x, y + 9, buf);
}

/* Draws the lap time banner's text on the race HUD. */
#include "race_font.h"
#include "gtmain_internal.h"

void font_printf(int, int, int, char *, ...);
void font_set_face(int font);
void font_set_tint(unsigned int rgb);

void draw_lap_record_banner(int style, char *text)
{
    int ot;

    ot = g_gtmain_ot_cur_prio2_hud;
    font_set_tint(0x80);
#if !defined(VERSION_US) && !defined(VERSION_EU)
    font_set_face(RACE_FONT_8);
    font_printf(ot, 0x60, 0x44, "Lap ");
#endif
    font_set_face(RACE_FONT_12);
    font_printf(ot, 0x78, 0x42, text);
}

#include "car_physics.h"
#include "lap_time_list.h"
#include "race_font.h"
#include "race_labels.h"
#include "region.h"
#include "total_time.h"
#include "gtmain_internal.h"

void font_draw_mono_string(int ot, int x, int y, char *s);
void font_set_face(int font);
void font_set_tint(unsigned int rgb);

void draw_split_time_delta(char *text)
{
    int color = 0x808080;
    int oppositeColor = 0x808080;
    int sign = *text;
    int ot = g_gtmain_ot_cur_prio2_hud;
    int oppositeSign = sign;

    switch (sign) {
    case '+':
        color = 0x8080;
        oppositeColor = 0x8000;
        oppositeSign = '-';
        break;
    case '-':
        color = 0x8000;
        oppositeColor = 0x8080;
        oppositeSign = '+';
        break;
    }
    font_set_face(RACE_FONT_8);
    font_set_tint(color);
    if (!g_gtmain_split_screen_flag) {
        int y = g_gtmain_finish_phase ? 106 : 82;
        font_draw_mono_string(ot, 120, y, text);
    } else {
        font_draw_mono_string(ot, 120, 82, text);
        *text = oppositeSign;
        font_set_tint(oppositeColor);
        font_draw_mono_string(ot, 120, 190, text);
        *text = sign;
    }
}

/* Blinking replay label in the lower left corner during a replay. */

extern signed char g_gtmain_replay_blink_counter;
extern char g_gtmain_replay_label[];
extern int replay_mode;
extern void *g_gtmain_ot_cur_prio2_hud;
#ifdef VERSION_WEST
int font_print_string(int ot, int x, int y, int text);
#else
void font_draw_mono_string(int ot, int x, int y, char *s);
#endif

void draw_replay_label(void)
{
    if (replay_mode == 1 && g_gtmain_replay_blink_counter >= 0) {
        font_set_face(RACE_FONT_8);
        font_set_tint(0x808080);
#ifdef VERSION_WEST
        font_print_string((int)g_gtmain_ot_cur_prio2_hud, REPLAY_LABEL_X, REPLAY_LABEL_Y, (int)g_gtmain_replay_label);
#else
        font_draw_mono_string((int)g_gtmain_ot_cur_prio2_hud, REPLAY_LABEL_X, REPLAY_LABEL_Y, g_gtmain_replay_label);
#endif
    }
}

#if defined(VERSION_US)
#define k_gtmain_split_hud_p2_pos_rect k_gtmain_us_split_hud_p2_pos_rect
#define k_gtmain_split_hud_p1_pos_rect k_gtmain_us_split_hud_p1_pos_rect
#define g_gtmain_ot_cur_prio2_hud g_gtmain_us_ot_cur_prio2_hud
#elif defined(VERSION_EU)
#define k_gtmain_split_hud_p2_pos_rect g_gtmain_eu_split_p1_pos_rect
#define k_gtmain_split_hud_p1_pos_rect g_gtmain_eu_split_p2_pos_rect
#define g_gtmain_ot_cur_prio2_hud g_gtmain_eu_ot_cur_prio2_hud
#endif

extern short k_gtmain_split_hud_p2_pos_rect[];
extern short k_gtmain_split_hud_p1_pos_rect[];
extern void *g_gtmain_ot_cur_prio2_hud;
void draw_meter(int ctx, int x, int y, char *car);
void draw_wheel_icon(unsigned int *ot, int x, int y, CarSlot *car);
struct BannerRenderCtx;
void draw_race_status_banner(int ot, int y, struct BannerRenderCtx *context);
void draw_race_position(int ot, int x, int y, short *box, char *car);
void draw_lap_counter(void *ot, int x, int y, CarSlot *car);

#ifdef VERSION_EU
#define OFF_STEP 4
#define X_BASE 8
#define OFF2_Y 38
#else
#define OFF_STEP 12
#define X_BASE 16
#define OFF2_Y 30
#endif

void draw_split_hud(int player, int car)
{
    int ot;
    int off;
    int bottom_y_offset;
    int message_y;

    off = player ? 0 : OFF_STEP;
    ot = (int)g_gtmain_ot_cur_prio2_hud + 4;
    bottom_y_offset = off ^ OFF_STEP;
    message_y = 8;
    if (player) {
        message_y = 20;
    }
    draw_race_status_banner(ot, message_y, car);
    draw_lap_counter(ot, 16, X_BASE - off, car);
    draw_race_position(ot, 64, X_BASE - off, player ? k_gtmain_split_hud_p2_pos_rect : k_gtmain_split_hud_p1_pos_rect, car);
    draw_meter(ot, 0xee, bottom_y_offset + OFF2_Y, car);
    draw_wheel_icon(ot, 16, bottom_y_offset + 72, (CarSlot *)car);
}
#undef k_gtmain_split_hud_p2_pos_rect
#undef k_gtmain_split_hud_p1_pos_rect
#undef g_gtmain_ot_cur_prio2_hud
#undef OFF_STEP
#undef X_BASE
#undef OFF2_Y

extern struct RaceResultLabel g_gtmain_track_banner_labels[];
int font_print_string(int ot, int x, int y, int text);

static void draw_race_label_by_index(int ot, int y, int color, int index)
{
    int offset;

    font_set_face(RACE_FONT_12);
    font_set_tint(color);
    offset = index << 3;
    font_print_string(ot, *(short *)((char *)g_gtmain_track_banner_labels + offset), y, *(int *)((char *)&g_gtmain_track_banner_text_base + offset));
}

extern struct RaceResultLabel g_gtmain_race_caption_labels[];

void draw_caption(int ot, int y, int color, int index)
{
    int offset;

    font_set_face(RACE_FONT_24);
    font_set_tint(color);
    offset = index << 3;
    font_print_string(ot, *(short *)((char *)g_gtmain_race_caption_labels + offset), y, *(int *)((int)&g_gtmain_race_caption_text_base + offset));
}

void draw_race_times(int ot)
{
#ifdef VERSION_EU
    draw_total_time(ot, 0x10, 0x28);
    draw_lap_time_list(ot, 0x10, 0x3e);
    draw_total_record(ot, 0xe0, 0x08);
    draw_fastest_lap(ot, 0xe0, 0x1e);
#else
    draw_total_time(ot, 0x10, 0x30);
    draw_lap_time_list(ot, 0x10, 0x46);
    draw_total_record(ot, 0xe0, 0x10);
    draw_fastest_lap(ot, 0xe0, 0x26);
#endif
}

extern char g_gtmain_car_slots[];
extern short g_gtmain_active_car_count;
extern int g_gtmain_hud_minimap_hide_flag;
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);
void *add_tpage_prim(unsigned int *ot, unsigned short tpage);
void *add_sprite_prim(unsigned int *ot, unsigned int xy0, unsigned int uv0, unsigned int wh, unsigned int rgb0);

typedef struct {
    short x0, y0, x1, y1;
} MapRect;

typedef struct {
    MapRect outline;
    MapRect fill;
} MapMarker;

void draw_course_map(int ot, int x, int y)
{
    MapMarker markers[6];
    int i, active;

    if (*(unsigned char *)&g_gtmain_hud_minimap_hide_flag == 0) {
        x -= 16;
        i = 0;
        active = 0;
        if (i < g_gtmain_active_car_count) {
            CarSlot *cars = (CarSlot *)g_gtmain_car_slots;
            MapMarker *map = markers;
            do {
                CarSlot *car = (CarSlot *)(i * sizeof(*cars) + (unsigned int)cars);
                MapMarker *marker = &map[i];
                if (car->flags & 1) {
                    int dx, dy, sx, sy;
                    active++;
                    dx = (((short *)&car->pose[0].pos.x)[1] * 163 >> 12) + 48;
                    sx = x + dx;
                    dy = (((short *)&car->pose[0].pos.z)[1] * 163 >> 12) - 48;
                    sy = y - dy;
                    marker->outline.x0 = sx - 2;
                    marker->outline.y0 = sy - 2;
                    marker->outline.x1 = sx + 1;
                    marker->outline.y1 = sy + 1;
                    marker->fill.x0 = sx - 1;
                    marker->fill.y0 = sy - 1;
                    marker->fill.x1 = sx;
                    marker->fill.y1 = sy;
                }
            } while (++i < g_gtmain_active_car_count);
        }
        draw_rect_poly(ot, &markers[0].fill, 0xff);
        draw_rect_poly(ot, &markers[0].outline, 0);
        for (i = 1; i < active; i++) {
            draw_rect_poly(ot, &markers[i].fill, 0xff00);
        }
        for (i = 1; i < active; i++) {
            draw_rect_poly(ot, &markers[i].outline, 0);
        }
        add_sprite_prim(ot, (x & 0xffff) | ((y + 16) << 16), 0x181a1080, 0x500060, 0x808080);
        add_tpage_prim(ot, 0x206);
    }
}

#ifdef VERSION_US
void draw_player_race_position_us(int ot, int car, int unused);
#elif defined(VERSION_EU)
void draw_player_race_position_eu(int ot, int car, int unused);
#else
void draw_player_race_position(int ot, int car, int unused);
#endif

int draw_race_hud(int ot)
{
    char *p = g_gtmain_car_slots;
#ifdef VERSION_EU
    draw_meter(ot, 238, 158, p);
    draw_race_status_banner(ot, 68, p);
    draw_lap_counter((void *)ot, 16, 8, (CarSlot *)p);
#else
    draw_meter(ot, 238, 150, p);
    draw_race_status_banner(ot, 68, p);
    draw_lap_counter((void *)ot, 16, 16, (CarSlot *)p);
#endif
#ifdef VERSION_US
    draw_player_race_position_us(ot, p, 0);
#elif defined(VERSION_EU)
    draw_player_race_position_eu(ot, p, 0);
#else
    draw_player_race_position(ot, p, 0);
#endif
    draw_course_map(ot, 16, 144);
}

/* Replay start captions: the course caption and the blinking replay label while the countdown runs. */

extern struct RaceResultLabel g_gtmain_caption_replay_entry[];
extern short start_countdown_frames;

void draw_replay_start_captions(void)
{
    int ot;

    if (start_countdown_frames != 0 && replay_mode == 1) {
        ot = (int)g_gtmain_ot_cur_prio2_hud;
        font_set_face(RACE_FONT_24);
        font_set_tint(0x808080);
        font_print_string(ot, g_gtmain_caption_replay_entry[4].x, 0x44, g_gtmain_caption_replay_entry[4].text);
        if (g_gtmain_replay_blink_counter >= 0) {
            font_print_string(ot, g_gtmain_caption_replay_entry[0].x, 0x60, g_gtmain_caption_replay_entry[0].text);
        }
    }
}

/* Race HUD of the current game mode: replay label, transmission choice, the mode's own display. */
#include "game_mode.h"

extern signed char g_gtmain_prestart_gear_select;
extern unsigned char g_gtmain_active_event_kind;
int time_attack_draw(void);
void draw_license_overlay(void);
void draw_race_gap_banner(void);
void draw_transmission_choice_boxes(void);
void championship_draw(void);
void speed_test_draw(void);
int arcade_draw(void);
#if defined(VERSION_US) || defined(VERSION_EU)
extern void *g_gtmain_ot_cur_prio2_hud;
void draw_start_countdown(int ot, int y);
#endif
void draw_replay_label(void);

void draw_mode_race_hud(void)
{
    int choosing;
    unsigned char mode;

#ifdef VERSION_US
    draw_replay_label();
#elif defined(VERSION_EU)
    draw_replay_label();
#else
    draw_replay_label();
#endif
    choosing = g_gtmain_prestart_gear_select;
    if (choosing != 0) {
        draw_transmission_choice_boxes();
    }
    mode = g_gtmain_active_event_kind;
    switch (mode) {
    case GAME_MODE_ARCADE:
        arcade_draw();
        break;
    case GAME_MODE_TIME_TRIAL:
        time_attack_draw();
        break;
    case GAME_MODE_CHAMPIONSHIP:
        championship_draw();
        break;
    case GAME_MODE_LICENSE:
        draw_license_overlay();
        break;
    case GAME_MODE_SPECIAL_EVENT:
        speed_test_draw();
        break;
    case GAME_MODE_2P_BATTLE:
        draw_race_gap_banner();
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_start_countdown((int)g_gtmain_ot_cur_prio2_hud, 0x6e);
#endif
        break;
    }
}

#include "championship_stage.h"
#include "race_font.h"
#include "race_labels.h"
#include "region.h"
#include "screen_rect.h"
#include "gtmain_internal.h"

extern struct RaceResultLabel g_gtmain_race_caption_labels[];
extern const char g_gtmain_decimal_format[4];
static int start_countdown_colours[] = {0x80, 0x8080};
static int start_countdown_blink = 0;
void font_printf(int ot, int x, int y, char *fmt, ...);
void font_set_face(int font);
void font_set_tint(unsigned int rgb);
int font_print_string(int ot, int x, int y, int text);

void draw_start_countdown(int ot, int y)
{
    int frames;
    int seconds;
    int blink;
    int colour;

    frames = start_countdown_frames;
    seconds = start_countdown_seconds;
    if (frames != 0 && seconds < 4) {
        font_set_face(RACE_FONT_24);
        blink = start_countdown_blink;
        start_countdown_blink = blink + 1;
        colour = start_countdown_colours[blink & 1];
        font_set_tint(colour);
        if (seconds != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
            font_printf(ot, 0x97, y, (int)"%d", seconds);
#else
            font_printf(ot, 0x97, y, (int)g_gtmain_decimal_format, seconds);
#endif
        } else {
            font_print_string(ot, ((short *)g_gtmain_race_caption_labels)[0], y, ((char **)g_gtmain_race_caption_labels)[1]);
        }
    }
}

/* Championship stage caption (Qualify, Final, Test Run) above the start countdown. */

extern struct RaceResultLabel g_gtmain_caption_test_run_entry[];
extern struct RaceResultLabel g_gtmain_caption_qualify_entry[];
extern struct RaceResultLabel g_gtmain_caption_course_name_entry[];
void draw_championship_start_caption(int ot, int y, int stage, int second_line)
{
    if (start_countdown_seconds != 0) {
        font_set_face(RACE_FONT_24);
        font_set_tint(0x808080);
        if (stage == CHAMP_STAGE_QUALIFY) {
            font_print_string(ot, g_gtmain_caption_qualify_entry[0].x, y, g_gtmain_caption_qualify_entry[0].text);
            y += 28;
            if (second_line != 0) {
                font_print_string(ot, g_gtmain_caption_qualify_entry[1].x, y, g_gtmain_caption_qualify_entry[1].text);
            }
            y += 28;
        } else if (stage == CHAMP_STAGE_FINAL) {
            font_print_string(ot, g_gtmain_caption_course_name_entry[0].x, y, g_gtmain_caption_course_name_entry[0].text);
            y += 28;
            if (second_line != 0) {
                font_print_string(ot, g_gtmain_caption_course_name_entry[1].x, y, g_gtmain_caption_course_name_entry[1].text);
            }
            y += 28;
        } else {
            font_print_string(ot, g_gtmain_caption_test_run_entry[0].x, y, g_gtmain_caption_test_run_entry[0].text);
            y += 28;
            if (second_line != 0) {
                font_print_string(ot, g_gtmain_caption_test_run_entry[2].x, y, g_gtmain_caption_test_run_entry[2].text);
            }
            y += 28;
        }
        y += 16;
    } else if (stage == CHAMP_STAGE_QUALIFY) {
        y += 28;
    } else {
        y += 56;
    }
    draw_start_countdown(ot, y);
}

/* Race title caption (time trial, speed test) above the start countdown. */


void draw_race_title_countdown(int ot, int y, int caption)
{
    if (caption >= 0 && start_countdown_seconds != 0) {
        int x;
        int text;

        font_set_face(RACE_FONT_24);
        font_set_tint(0x808080);
        x = *(short *)((char *)g_gtmain_race_caption_labels + caption * 8);
        text = *(int *)((char *)&g_gtmain_race_caption_text_base + caption * 8);
        font_print_string(ot, x, y, text);
        y += 44;
    } else {
        y += 28;
    }
    draw_start_countdown(ot, y);
}

/* Result screen banner: a caption on a shaded band across the top of the screen. */

ScreenRect k_gtmain_result_banner_top_rect = { 0, 0, 320, RESULT_BANNER_TOP_H };
ScreenRect k_gtmain_result_banner_sub_rect = { 0, RESULT_BANNER_TOP_H, 320, RESULT_BANNER_SUB_H };
void draw_caption(int ot, int y, int color, int index);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);

void draw_result_banner(int ot, int caption, int shade)
{
    draw_caption(ot, RESULT_BANNER_CAPTION_Y, 0x808080, caption);
    draw_rect_poly((unsigned int *)ot, (unsigned int *)&k_gtmain_result_banner_top_rect, shade);
    draw_rect_poly((unsigned int *)ot, (unsigned int *)&k_gtmain_result_banner_sub_rect, 0);
}

/* Fill colour of the selected choice box: red and green rise and fall over 16 frames. */
extern short g_gtmain_footer_choice_blink;

int choice_box_blink_color(int code)
{
    int blink = g_gtmain_footer_choice_blink;
    int level = blink & 7;
    if (blink & 8) {
        level ^= 7;
    }
    level <<= 5;
    return (code << 24) | ((level & 0xff) | ((level & 0xff) << 8));
}

void *draw_rect_outline(void *ot, const void *rect, unsigned int color);

/* box: x0, y0, x1, y1 */
void draw_choice_box(unsigned int *ot, unsigned int fill, const char *label, short *box, int left)
{
    int width;

    font_set_face(RACE_FONT_8);
    font_set_tint(0x808080);
    width = font_string_width(1, label);
    font_print_string(ot, left + (box[2] - box[0] - width) / 2, box[1] + 4, label);
    draw_rect_outline(ot, box, 0x404040);
    draw_rect_poly(ot, box, fill);
}

/* Draws the two choice boxes with the selected one blinking. */

extern short k_gtmain_footer_choice_left_rect[4];
extern short k_gtmain_footer_choice_right_rect[4];

void draw_two_choice_boxes(void *ot, void *left_label, void *right_label)
{
    int left = choice_box_blink_color(0);
    int right = 0;
    if (g_gtmain_footer_choice_index != 0) {
        int blink_color = left;
        left = right;
        right = blink_color;
    }
    draw_choice_box(ot, left, left_label, k_gtmain_footer_choice_left_rect, 64);
    draw_choice_box(ot, right, right_label, k_gtmain_footer_choice_right_rect, 160);
}

/* Two-box choice at the foot of the race screens (replay or next, AT or MT): selection, input, backdrop. */

short g_gtmain_footer_choice_index = 0;
short g_gtmain_footer_choice_blink = 0;
short k_gtmain_footer_choice_left_rect[4] = { 64, 209, 160, 225 };
short k_gtmain_footer_choice_right_rect[4] = { 160, 209, 256, 225 };
#if defined(VERSION_US) || defined(VERSION_EU)
short k_gtmain_footer_backdrop_rect[12] = { 0, 216, 320, 240, 64, 184, 160, 200, 160, 184, 256, 200 };
#else
short k_gtmain_footer_backdrop_rect[4] = { 0, 216, 320, 240 };
short k_gtmain_transmission_left_rect[4] = { 64, 184, 160, 200 };
short k_gtmain_transmission_right_rect[4] = { 160, 184, 256, 200 };
#endif

void draw_choice_footer_bar(int ot)
{
    draw_rect_poly(ot, (int)k_gtmain_footer_backdrop_rect, 0);
}

void choice_box_reset(void)
{
    g_gtmain_footer_choice_blink = 0;
    g_gtmain_footer_choice_index = 0;
}

int choice_box_update_input(void)
{
    unsigned short blink = g_gtmain_footer_choice_blink;
    int selection = g_gtmain_footer_choice_index;
    unsigned short buttons = *(unsigned short *)&g_gtmain_p1_pad_pressed;
    ++blink;
    g_gtmain_footer_choice_blink = blink;
    if (buttons & 0x80) {
        play_race_sfx(0);
        g_gtmain_footer_choice_blink = 0;
        if (--selection == -1)
            selection = 1;
    }
    if (buttons & 0x20) {
        play_race_sfx(0);
        g_gtmain_footer_choice_blink = 0;
        if (++selection >= 2)
            selection = 0;
    }
    g_gtmain_footer_choice_index = selection;
    if (buttons & 0x6000)
        return (short)selection;
    if (buttons & 0x9000)
        return -1;
    return -2;
}

int choice_box_confirm_pressed(void)
{
    return (unsigned char)((*(unsigned short *)&g_gtmain_p1_pad_pressed & 0x6000) != 0);
}

void choice_box_init_transmission(void)
{
    g_gtmain_footer_choice_index = g_gtmain_car0_trans_mode != 0;
}

#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl k_gtmain_transmission_left_rect\nk_gtmain_transmission_left_rect = k_gtmain_footer_backdrop_rect + 8\n"
    "\t.globl k_gtmain_transmission_right_rect\nk_gtmain_transmission_right_rect = k_gtmain_footer_backdrop_rect + 16\n");
#endif
