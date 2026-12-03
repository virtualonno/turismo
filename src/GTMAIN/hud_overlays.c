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
void draw_race_status_banner(int ot, int y, void *context);
void draw_race_position(int ot, int x, int y, short *box, char *car);
struct LapCounterCarSlot;
void draw_lap_counter(void *ot, int x, int y, struct LapCounterCarSlot *car);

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
    draw_lap_counter((void *)ot, 16, 8, (struct LapCounterCarSlot *)p);
#else
    draw_meter(ot, 238, 150, p);
    draw_race_status_banner(ot, 68, p);
    draw_lap_counter((void *)ot, 16, 16, (struct LapCounterCarSlot *)p);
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
