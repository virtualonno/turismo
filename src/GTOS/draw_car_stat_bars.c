#include "screen_rect.h"
#include "gtos_internal.h"

static __inline__ void set_rect(ScreenRect *dst, short x0, short y0, short x1, short y1)
{
    ScreenRect t = { x0, y0, x1, y1 };
    *dst = t;
}
int menu_gray_color(int gray);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);

static void draw_stat_bar(int ot, int bar_x, int y, int brightness, int val, int limit)
{
    ScreenRect r;
    int i;

    if (limit < val) {
        val = limit;
    }
    for (i = 0; i < 4; i++) {
        int x = bar_x + (i + 1) * 8;
        set_rect(&r, x, y, x, y + 6);
        draw_rect_poly(ot, &r, menu_gray_color((brightness * 40) / 255));
    }
    if (val > 0) {
        int w = (val * 40) / 255;
        int red = (val * brightness) / 255;
        int blue = ((255 - val) * brightness) / 255;
        set_rect(&r, bar_x, y, bar_x + w - 1, y + 6);
        draw_rect_poly(ot, &r, (red & 0xff) | ((blue & 0xff) << 16));
    }
    set_rect(&r, bar_x, y, bar_x + 39, y + 6);
    draw_rect_poly(ot, &r, menu_gray_color((brightness * 40) / 255));
}

static void draw_stat_bar(int, int, int, int, int, int);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
void font_set_face(int font);
void font_set_mode(int code);
void font_set_tint(unsigned int rgb);

#if defined(VERSION_US)
extern char g_gtos_us_car_stat_labels[];
#define STAT_LABELS g_gtos_us_car_stat_labels
#elif defined(VERSION_EU)
extern char g_gtos_eu_car_stat_labels[];
#define STAT_LABELS g_gtos_eu_car_stat_labels
#else
extern char k_gtos_jp_car_stat_max_speed_label[];
extern char k_gtos_jp_car_stat_accel_label[];
extern char k_gtos_jp_car_stat_handling_label[];
#endif

void draw_car_stat_bars(int ot, int stats_buf, int x, int y, int brightness, int index)
{
    unsigned char *stats = (unsigned char *)stats_buf + index * 4;
    int limit;
    int barX;
#if defined(VERSION_US) || defined(VERSION_EU)
    int labelX;
    char *labels;
#endif

    if (stats[0] < 27) {
        stats[0]++;
    }
    limit = stats[0];
    limit -= 12;
    if (limit < 0) {
        limit = 0;
    }
    limit *= 17;
    barX = x + 75;
    draw_stat_bar(ot, barX, y, brightness, stats[1], limit);
    draw_stat_bar(ot, barX, y + 9, brightness, stats[2], limit);
    draw_stat_bar(ot, barX, y + 18, brightness, stats[3], limit);
    font_set_tint(menu_gray_color(brightness >> 2));
    font_set_face(1);
    font_set_mode(0);
#if defined(VERSION_US) || defined(VERSION_EU)
    labelX = x - 2;
    labels = STAT_LABELS;
    draw_spaced_text(ot, labelX, y - 1, (int)labels, 0);
    draw_spaced_text(ot, labelX, y + 8, (int)(labels + 14), 0);
    draw_spaced_text(ot, labelX, y + 17, (int)(labels + 27), 0);
#else
    draw_spaced_text(ot, x, y - 1, (int)k_gtos_jp_car_stat_max_speed_label, 0);
    draw_spaced_text(ot, x, y + 8, (int)k_gtos_jp_car_stat_accel_label, 0);
    draw_spaced_text(ot, x, y + 17, (int)k_gtos_jp_car_stat_handling_label, 0);
#endif
}
