#include "dyno_format.h"
#include "gear_chart.h"
#include "gt_crt.h"
#include "race_font.h"
#include "screen_rect.h"
#include "gtmain_internal.h"

struct GearData4BDFC {
    int n_gears;
    unsigned short min_rpm[7];
    unsigned short max_rpm[7];
    unsigned short min_spd[7];
    unsigned short max_spd[7];
    unsigned short pad[2];
};

extern char g_gtmain_unit_rpm_upper[];
#if defined(VERSION_US) || defined(VERSION_EU)
#define k_gtmain_unit_kmh (g_gtmain_unit_rpm_upper + 4)
#define k_gtmain_fmt_rpm_lower (g_gtmain_unit_rpm_upper + 9)
#else
extern char k_gtmain_unit_kmh[];
extern char k_gtmain_fmt_rpm_lower[];
#endif
extern char *k_gtmain_gear_graph_gear_labels[];

void font_set_face(int font);
int menu_gray_color(int level);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);
void font_set_tint(unsigned int rgb);
void draw_text_fixed_pitch(int ot, int x, int y, char *str, int pitch, int font);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
void car_calc_gear_chart(void *spec, void *chart);
int menu_palette_color(int index, int level);
void chart_line_draw(int ot, int x, int y, int x0, int y0, int x1, int y1, struct ChartScale *scale, int palette, int shade);

static inline int text_w1(char *s)
{
    return crt_strlen(s) * 7 + 1;
}

static inline int text_w75(char *s)
{
    return crt_strlen(s) * 7 - 75;
}


static const struct ChartScale initial_gear_scale = { 110, 74, 350, 1 };
const char dyno_decimal_format[4] = "%d";

void gear_chart_draw(int ot, int x, int y, int alpha, int sel_gear, int tx, int ty)
{
    struct GearData4BDFC data;
    ScreenRect r;
    char str[16];
    struct ChartScale scale = initial_gear_scale;
    int col;
    int n_gears;
    struct GearData4BDFC *dp;
    int peak_rpm;
    int y80;
    int i;
    
    font_set_face(RACE_FONT_8);
    col = menu_gray_color(alpha - (alpha >> 2));
    r = screen_rect_make(x, y, x + 1, y + 79);
    draw_rect_poly(ot, &r, col);
    r = screen_rect_make(x, y + 78, x + 109, y + 79);
    draw_rect_poly(ot, &r, col);
    font_set_tint(col);
    draw_text_fixed_pitch(ot, x + 4, y - 4, g_gtmain_unit_rpm_upper, 7, 1);
    draw_spaced_text(ot, x + 94, y + 69, k_gtmain_unit_kmh, 0);

    dp = &data;
    i = 0;
    car_calc_gear_chart(g_gtmain_car_specs, dp);
    n_gears = data.n_gears;
    peak_rpm = data.max_rpm[n_gears - 1];
    scale.dy = peak_rpm;
    font_set_tint(menu_palette_color(7, alpha >> 1));
    y80 = y + 80;

    for (; i < n_gears; i++) {
        int line_col = 2;
        struct GearData4BDFC *p = (struct GearData4BDFC *)((char *)dp + i * 2);
        if (sel_gear == i) {
            chart_line_draw(ot, x, y80, 0, p->max_rpm[0], p->max_spd[0], p->max_rpm[0], &scale, 7, alpha >> 1);
            crt_sprintf_gtos_alias(str, dyno_decimal_format, p->max_rpm[0]);
            draw_text_fixed_pitch(ot, x - text_w1(str), y80 - (p->max_rpm[0] * 74) / peak_rpm - 4, str, 7, 1);

            chart_line_draw(ot, x, y80, 0, p->min_rpm[0], p->min_spd[0], p->min_rpm[0], &scale, 7, alpha >> 1);
            crt_sprintf_gtos_alias(str, dyno_decimal_format, p->min_rpm[0]);
            draw_text_fixed_pitch(ot, x - text_w1(str), y80 - (p->min_rpm[0] * 74) / peak_rpm - 4, str, 7, 1);
            line_col = 4;
        }
        chart_line_draw(ot, x, y80, p->min_spd[0], p->min_rpm[0], p->max_spd[0], p->max_rpm[0], &scale, line_col, alpha);
    }

    font_set_tint(menu_palette_color(6, alpha >> 2));
    {
        int half_a = alpha >> 1;
        for (i = 100; i < 400; i += 100) {
            chart_line_draw(ot, x, y80, i, 0, i, (peak_rpm * 80) / 74, &scale, 5, half_a);
            crt_sprintf_gtos_alias(str, dyno_decimal_format, i);
            draw_spaced_text(ot, x + (i * 110) / 350 - 16, y + 80, str, 0);
        }

        for (i = 2000; i < peak_rpm; i += 2000) {
            chart_line_draw(ot, x, y80, 0, i, 350, i, &scale, 5, half_a);
            crt_sprintf_gtos_alias(str, dyno_decimal_format, i);
            draw_text_fixed_pitch(ot + 4, x - text_w1(str), y80 - (i * 74) / peak_rpm, str, 7, 1);
        }

        {
            int len;
            chart_line_draw(ot, x, y80, 0, peak_rpm, 350, peak_rpm, &scale, 5, half_a);
            crt_sprintf_gtos_alias(str, dyno_decimal_format, peak_rpm);
            len = crt_strlen(str);
            font_set_tint(menu_palette_color(6, alpha >> 1));
            {
                int w = len * 7 + 1;
                draw_text_fixed_pitch(ot, x - w, y + 2, str, 7, 1);
            }
        }
    }

    for (i = 0; i < n_gears - 1; i++) {
        font_set_tint(menu_gray_color(alpha >> 1));
        crt_sprintf_gtos_alias(str, "--%s", k_gtmain_gear_graph_gear_labels[i]);
        draw_text_fixed_pitch(ot, tx, ty, str, 7, 1);
        draw_text_fixed_pitch(ot, tx + 75, ty, k_gtmain_unit_kmh, 7, 1);
        font_set_tint(menu_palette_color(6, alpha >> 1));
        crt_sprintf_gtos_alias(str, dyno_decimal_format, data.max_spd[i]);
        draw_text_fixed_pitch(ot, tx - text_w75(str), ty, str, 7, 1);
        ty += 9;
    }

    font_set_tint(menu_gray_color(alpha >> 1));
    crt_sprintf_gtos_alias(str, k_gtmain_fmt_rpm_lower, data.max_rpm[0]);
    draw_text_fixed_pitch(ot, tx + 47, ty + 2, str, 7, 1);
}

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_tune_empty[];
extern char g_gear_label_1[];
extern char g_gear_label_2[];
extern char g_gear_label_3[];
extern char g_gear_label_4[];
extern char g_gear_label_5[];
extern char g_gear_label_6[];
char *k_gtmain_gear_graph_gear_labels[7] = {
    g_gear_label_1, g_gear_label_2, g_gear_label_3, g_gear_label_4,
    g_gear_label_5, g_gear_label_6, g_tune_empty
};
#else
extern char k_gtmain_str_ordinal_2nd[], k_gtmain_str_ordinal_3rd[], k_gtmain_str_ordinal_4th[];
extern char k_gtmain_str_ordinal_5th[], k_gtmain_str_ordinal_6th[], k_gtmain_str_ordinal_7th[];
char *k_gtmain_gear_graph_gear_labels[7] = {
    k_gtmain_str_ordinal_2nd, k_gtmain_str_ordinal_3rd, k_gtmain_str_ordinal_4th,
    k_gtmain_str_ordinal_5th, k_gtmain_str_ordinal_6th, k_gtmain_str_ordinal_7th, g_tune_empty
};
#endif

void chart_curve_draw(int ot, int x, int y, int shade, int count, unsigned short *xs, unsigned short *ys, int scale, int palette)
{
    int i;
    for (i = 0; i < count; i++) {
        chart_line_draw(ot, x, y, xs[i], ys[i], xs[i + 1], ys[i + 1], scale, palette, shade);
    }
}

void dyno_peak_draw(int ot, int x, int y, int alpha, int peak_val, char *val_str, char *peak_str, int col_id, char *unit_str)
{
    char str[16];
    int half_alpha;
    int col;
    int str_x;

    font_set_face(RACE_FONT_8);
    half_alpha = alpha >> 1;
    col = menu_palette_color(col_id, half_alpha);
    font_set_tint(col);
    draw_spaced_text(ot, x - 112, y, (int)unit_str, 0);
    crt_sprintf_gtos_alias(str, dyno_decimal_format, peak_val);
    font_set_tint(menu_gray_color(alpha >> 2));
    x -= crt_strlen(g_gtmain_unit_rpm_upper) * 7;
    draw_text_fixed_pitch(ot, x, y + 16, g_gtmain_unit_rpm_upper, 7, 1);
    x -= crt_strlen(str) * 7;
    str_x = crt_strlen(peak_str) * 7;
    str_x = x - str_x;
    draw_text_fixed_pitch(ot, str_x, y + 16, peak_str, 7, 1);
    font_set_tint(menu_palette_color(6, half_alpha));
    draw_text_fixed_pitch(ot, x, y + 16, str, 7, 1);
    font_set_face(RACE_FONT_12);
    draw_text_fixed_pitch(ot, str_x - crt_strlen(val_str) * 8, y + 9, val_str, 8, 2);
}

#if defined(VERSION_US) || defined(VERSION_EU)
#define DYNO_STR_X1000_RPM (g_gtmain_unit_power_ps + 29)
#define DYNO_STR_TORQUE_UNIT (g_gtmain_unit_power_ps + 38)
#define DYNO_STR_TORQUE_UNIT_SLASH (g_gtmain_unit_power_ps + 44)
#define DYNO_STR_POWER_UNIT_SLASH (g_gtmain_unit_power_ps + 51)
#define DYNO_STR_MAX_POWER (g_gtmain_unit_power_ps + 55)
#define DYNO_STR_MAX_TORQUE (g_gtmain_unit_power_ps + 71)
#else
extern char k_gtmain_unit_x1000_rpm[];
extern char k_gtmain_unit_torque_kgm[];
extern char g_gtmain_unit_torque_kgm_slash[];
extern char k_gtmain_unit_power_ps_slash[];
extern char g_gtmain_str_max_power[];
extern char k_gtmain_str_max_torque[];
#define DYNO_STR_X1000_RPM k_gtmain_unit_x1000_rpm
#define DYNO_STR_TORQUE_UNIT k_gtmain_unit_torque_kgm
#define DYNO_STR_TORQUE_UNIT_SLASH ((char *)&g_gtmain_unit_torque_kgm_slash)
#define DYNO_STR_POWER_UNIT_SLASH k_gtmain_unit_power_ps_slash
#define DYNO_STR_MAX_POWER g_gtmain_str_max_power
#define DYNO_STR_MAX_TORQUE k_gtmain_str_max_torque
#endif


void dyno_chart_draw(int ot, int x, int y, int alpha, struct DynoData *data, int curve_alpha,
                   int px, int py, int tx, int ty, int draw_axes, int draw_text)
{
    struct ChartScale scale = { 95, 100, 1, 1 };
    ScreenRect r;
    char str[16];
    int col;
    int n_points;
    struct DynoCurve *curve;
    int half_alpha;
    int max_torque;
    int q_alpha;
    int y100;
    int max_rpm;
    int max_power;
    int step;
    int i;
    int len;

    q_alpha = alpha >> 2;
    curve = &data->curve;
    col = menu_gray_color(alpha - q_alpha);
    font_set_face(RACE_FONT_8);
    y100 = y + 100;
    half_alpha = alpha >> 1;
    font_set_tint(col);

    if (draw_axes) {
        draw_text_fixed_pitch(ot, x - 16, y - 4, g_gtmain_unit_power_ps, 7, 1);
        draw_text_fixed_pitch(ot, x + 101, y - 4, DYNO_STR_TORQUE_UNIT, 7, 1);
        draw_spaced_text(ot, x + 76, y + 91, DYNO_STR_X1000_RPM, 0);
        r = screen_rect_make(x, y, x + 1, y + 99);
        draw_rect_poly(ot, &r, col);
        r = screen_rect_make(x + 99, y, x + 99, y + 99);
        draw_rect_poly(ot, &r, col);
        r = screen_rect_make(x, y + 100, x + 99, y + 101);
        draw_rect_poly(ot, &r, col);
    }

    max_torque = data->max_torque;
    max_rpm = data->max_rpm;
    max_power = data->max_power;
    n_points = data->curve.n_points;
    scale.dx = max_rpm;
    scale.dy = max_power;

    if (draw_axes) {
        font_set_tint(menu_palette_color(6, q_alpha));
        for (i = 2000; i < max_rpm; i += 2000) {
            chart_line_draw(ot, x, y100, i, 0, i, max_power, &scale, 5, half_alpha);
            crt_sprintf_gtos_alias(str, dyno_decimal_format, i / 1000);
            draw_spaced_text(ot, x + (i * 95) / max_rpm - 4, y100 + 2, str, 0);
        }
    }

    scale.sy = 95;
    chart_curve_draw(ot, x, y100, curve_alpha, n_points - 1, curve->rpm, curve->power, (int)&scale, 2);

    if (draw_axes) {
        scale.sx = 100;
        font_set_tint(menu_palette_color(2, alpha >> 1));
        step = 100;
        if (max_power > 600) {
            step = 200;
        }
        for (i = step; i < max_power; i += step) {
            int dy;
            int w;
            chart_line_draw(ot, x, y100, 0, i, max_rpm, i, &scale, 7, half_alpha);
            crt_sprintf_gtos_alias(str, dyno_decimal_format, i);
            len = crt_strlen(str);
            dy = (i * 95) / max_power + 4;
            w = len * 7 + 1;
            draw_text_fixed_pitch(ot + 4, x - w, y100 - dy, str, 7, 1);
        }
    }

    scale.sx = 95;
    scale.sy = 80;
    scale.dy = max_torque;
    chart_curve_draw(ot, x, y100, curve_alpha, n_points - 1, curve->rpm, curve->torque, (int)&scale, 4);

    if (draw_axes) {
        scale.sx = 100;
        font_set_tint(menu_palette_color(4, alpha >> 1));
        step = 100;
        if (max_torque > 600) {
            step = 200;
        }
        for (i = step; i < max_torque + step; i += step) {
            int dy;
            chart_line_draw(ot, x, y100, 0, i, max_rpm, i, &scale, 5, half_alpha);
            crt_sprintf_gtos_alias(str, dyno_decimal_format, i / 10);
            dy = (i * 80) / max_torque + 4;
            draw_text_fixed_pitch(ot + 4, x + 101, y100 - dy, str, 7, 1);
        }
    }

    if (draw_text) {
        crt_sprintf_gtos_alias(str, dyno_decimal_format, curve->peak_power);
#ifdef VERSION_US
        dyno_peak_draw(ot, px, py, alpha, curve->peak_power_rpm, str, DYNO_STR_POWER_UNIT_SLASH, 2, DYNO_STR_MAX_POWER);
#elif defined(VERSION_EU)
        dyno_peak_draw(ot, px, py, alpha, curve->peak_power_rpm, str, DYNO_STR_POWER_UNIT_SLASH, 2, DYNO_STR_MAX_POWER);
#else
        dyno_peak_draw(ot, px, py, alpha, curve->peak_power_rpm, str, DYNO_STR_POWER_UNIT_SLASH, 2, DYNO_STR_MAX_POWER);
#endif
        max_torque = curve->peak_torque;
        i = max_torque / 10;
        crt_sprintf_gtos_alias(str, dyno_decimal_format, i);
        len = crt_strlen(str);
        str[len] = '.';
        str[len + 1] = (max_torque - i * 10) + '0';
        str[len + 2] = '\0';
#ifdef VERSION_US
        dyno_peak_draw(ot, tx, ty, alpha, curve->peak_torque_rpm, str, DYNO_STR_TORQUE_UNIT_SLASH, 4, DYNO_STR_MAX_TORQUE);
#elif defined(VERSION_EU)
        dyno_peak_draw(ot, tx, ty, alpha, curve->peak_torque_rpm, str, DYNO_STR_TORQUE_UNIT_SLASH, 4, DYNO_STR_MAX_TORQUE);
#else
        dyno_peak_draw(ot, tx, ty, alpha, curve->peak_torque_rpm, str, DYNO_STR_TORQUE_UNIT_SLASH, 4, DYNO_STR_MAX_TORQUE);
#endif
    }
}
