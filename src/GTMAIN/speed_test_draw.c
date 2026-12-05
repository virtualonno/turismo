#include "record_entry.h"
#include "lap_times.h"
#include "gt_crt.h"
#include "race_font.h"

#ifdef VERSION_US
extern void *g_gtmain_us_ot_cur_prio2_hud;
extern int g_gtmain_us_finish_phase;
extern char g_gtmain_us_car_slots[];
extern short g_gtmain_us_speed_test_max_speed;
extern unsigned int g_gtmain_us_speed_test_goal_time;
extern int g_gtmain_us_active_stage_phase;
extern unsigned char g_gtmain_us_speed_unit_flag;
extern char g_gtmain_us_str_goal_time[];
#define G_CTX ((int)g_gtmain_us_ot_cur_prio2_hud)
#define G_MODE (*(short *)&g_gtmain_us_finish_phase)
#define G_STATE g_gtmain_us_car_slots
#define G_MAXSPEED g_gtmain_us_speed_test_max_speed
#define G_GOALTIME g_gtmain_us_speed_test_goal_time
#define G_PHASE (*(unsigned char *)&g_gtmain_us_active_stage_phase)
#define G_SPEEDUNIT g_gtmain_us_speed_unit_flag
#define G_STR_GOALTIME g_gtmain_us_str_goal_time
#define Y_METER 150
#define Y_TOTALREC 16
#elif defined(VERSION_EU)
extern void *g_gtmain_eu_ot_cur_prio2_hud;
extern short g_gtmain_eu_finish_phase;
extern char g_gtmain_eu_car_slots[];
extern short g_gtmain_eu_speed_test_max_speed;
extern unsigned int g_gtmain_eu_speed_test_goal_time;
extern int g_gtmain_eu_active_stage_phase;
extern unsigned char g_gtmain_eu_speed_unit_flag;
extern char g_gtmain_eu_str_goal_time[];
#define G_CTX ((int)g_gtmain_eu_ot_cur_prio2_hud)
#define G_MODE g_gtmain_eu_finish_phase
#define G_STATE g_gtmain_eu_car_slots
#define G_MAXSPEED g_gtmain_eu_speed_test_max_speed
#define G_GOALTIME g_gtmain_eu_speed_test_goal_time
#define G_PHASE (*(unsigned char *)&g_gtmain_eu_active_stage_phase)
#define G_SPEEDUNIT g_gtmain_eu_speed_unit_flag
#define G_STR_GOALTIME g_gtmain_eu_str_goal_time
#define Y_METER 158
#define Y_TOTALREC 8
#else
extern void *g_gtmain_ot_cur_prio2_hud;
extern short g_gtmain_finish_phase;
extern char g_gtmain_car_slots[];
extern int g_gtmain_active_stage_phase;
#define G_CTX ((int)g_gtmain_ot_cur_prio2_hud)
#define G_MODE g_gtmain_finish_phase
#define G_STATE g_gtmain_car_slots
#define G_MAXSPEED g_gtmain_session_max_speed
#define G_GOALTIME ((unsigned int)g_gtmain_lap_times_ms[0])
#define G_PHASE (*(unsigned char *)&g_gtmain_active_stage_phase)
#define Y_METER 150
#define Y_TOTALREC 16
#endif

void draw_meter(int ctx, int x, int y, char *car);
void draw_total_record(int ot, int x, int y);
void draw_lap_time_banner(void);
struct BannerRenderCtx;
void draw_race_status_banner(int ot, int y, struct BannerRenderCtx *context);
void draw_race_title_countdown(int ot, int y, int caption);
void font_printf(int ot, int x, int y, char *fmt, ...);
void font_draw_mono_string(int ot, int x, int y, char *s);
void font_set_face(int font);
void font_set_tint(unsigned int rgb);
int font_string_width(int font, char *s);
int font_print_string(int ot, int x, int y, int text);
char *format_race_time(char *buf, unsigned int time_ms);

enum {
    SPEED_TEST_BANNER_GOAL_TIME = 6,
    SPEED_TEST_BANNER_MAX_SPEED = 7
};

static inline void draw_goal_banner(int ctx)
{
    char buf1[64];
#if defined(VERSION_US) || defined(VERSION_EU)
    char buf2[64];
    switch (G_MODE) {
    case SPEED_TEST_BANNER_GOAL_TIME:
        format_race_time(buf1, G_GOALTIME);
        crt_sprintf_gtos_alias(buf2, "%s %s", G_STR_GOALTIME, buf1);
        break;
    case SPEED_TEST_BANNER_MAX_SPEED:
        crt_sprintf_gtos_alias(buf2, "Max %d%s", G_MAXSPEED, !G_SPEEDUNIT ? "km/h" : "mph");
        break;
    default:
        return;
    }
    font_print_string(ctx, (320 - font_string_width(3, buf2)) >> 1, 68, buf2);
#else
    switch (G_MODE) {
    case SPEED_TEST_BANNER_GOAL_TIME:
        format_race_time(buf1, G_GOALTIME);
        font_print_string(ctx, 36, 68, "Goal Time");
        font_print_string(ctx, 156, 68, buf1);
        break;
    case SPEED_TEST_BANNER_MAX_SPEED:
        crt_sprintf_gtos_alias(buf1, "Max %dKm/h", G_MAXSPEED);
        font_print_string(ctx, (320 - font_string_width(3, buf1)) >> 1, 68, buf1);
        break;
    }
#endif
}

static inline void draw_phase_01(void)
{
    char time_buf[32];
    int ctx = G_CTX;
    char *state;

    font_set_face(RACE_FONT_24);
    font_set_tint(0x4080);
    state = G_STATE;
    draw_goal_banner(ctx);
    draw_race_title_countdown(ctx, 68, G_PHASE == SPEED_TEST_400M ? 10 : 11);
    draw_meter(ctx, 238, Y_METER, state);
    draw_lap_time_banner();
    draw_race_status_banner(ctx, 68, state);
    format_race_time(time_buf, G_GOALTIME);
    font_set_face(RACE_FONT_12);
    font_set_tint(0x80);
    font_draw_mono_string(ctx, 16, 200, time_buf);
    draw_total_record(ctx, 224, Y_TOTALREC);
}

static inline void draw_phase_2(void)
{
    int ctx = G_CTX;
    char *state;

    font_set_face(RACE_FONT_24);
    font_set_tint(0x4080);
    state = G_STATE;
    draw_goal_banner(ctx);
    draw_race_title_countdown(ctx, 68, 12);
    draw_meter(ctx, 238, Y_METER, state);
    draw_race_status_banner(ctx, 68, state);
    font_set_face(RACE_FONT_12);
    font_set_tint(0x80);
#if defined(VERSION_US) || defined(VERSION_EU)
    font_printf(ctx, 16, 200, "Max %d%s", G_MAXSPEED, !G_SPEEDUNIT ? "km/h" : "mph");
#else
    font_printf(ctx, 16, 200, "MAX %3dkm/h", G_MAXSPEED);
#endif
}

void speed_test_draw(void)
{
    switch (G_PHASE) {
    case SPEED_TEST_400M:
    case SPEED_TEST_1000M:
        draw_phase_01();
        break;
    case SPEED_TEST_MAX_SPEED:
        draw_phase_2();
        break;
    }
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
/* JP labels used by the speed and distance tests. */
const char k_gtmain_speed_test_max_label[12] = "Max Speed";
const char k_gtmain_speed_test_1000m_label[8] = "0-1000";
const char k_gtmain_speed_test_400m_label[8] = "0-400";
#endif
