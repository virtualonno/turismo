#include "texture_sprite.h"
#include "screen_rect.h"
#include "gtos_internal.h"

extern TextureSprite k_gtos_analog_gauge_cursor_sprite;
#if defined(VERSION_US)
extern char g_gtos_us_ctrl_gauge_sublabels[];
#define ADJUST_LABELS g_gtos_us_ctrl_gauge_sublabels
#elif defined(VERSION_EU)
extern char g_gtos_eu_ctrl_gauge_sublabels[];
#define ADJUST_LABELS g_gtos_eu_ctrl_gauge_sublabels
#else
extern char k_gtos_jp_ctrl_margin_label[];
extern char k_gtos_jp_ctrl_max_label[];
extern char k_gtos_jp_ctrl_not_avail_label[];
#endif

int menu_palette_color(int index, int level);
int menu_gray_color(int gray);
int menu_pulse_channel(int channel, int scale);
void draw_sprite(TextureSprite *, unsigned int *, int, int, int);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
void *add_tpage_prim(unsigned int *ot, unsigned short mode);
void font_set_face(int font);
void font_set_mode(int code);
void font_set_tint(unsigned int rgb);
void *draw_rect_outline(void *ot, const void *rect, unsigned int color);

void negcon_draw_pedal_gauge(int value, int lo, int hi, int margin, int limit,
                   int ot, int x, int y, int shade, int selection, char *label)
{
    ScreenRect rect;
    ScreenRect coords;
    int span;
    int halfShade;
    int labelY;

    font_set_face(2);
    font_set_mode(0);
    halfShade = shade >> 1;
    font_set_tint(menu_palette_color(7, halfShade));
    labelY = y + 9;
    span = hi - lo;
    draw_spaced_text(ot, x, labelY, (int)label, 0);
    if (value < 0) {
        font_set_tint(menu_gray_color(halfShade));
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_spaced_text(ot, x + 128, labelY, (int)(ADJUST_LABELS + 236), 0);
#else
        draw_spaced_text(ot, x + 128, labelY, (int)k_gtos_jp_ctrl_not_avail_label, 0);
#endif
    } else {
        int labelX;
        int v;
#if defined(VERSION_US) || defined(VERSION_EU)
        char *labels;
#endif

        value = clamp_int(value, lo, hi);
        v = value - lo;
        {
            short x0 = x + gauge_scale_x(v, span);
            short y0 = y + 1;
            coords.x0 = x0;
            coords.y0 = y0;
        }
        {
            short x1 = x + gauge_scale_x(v, span);
            short y1 = y + 6;
            coords.x1 = x1;
            coords.y1 = y1;
        }
        rect = coords;
#if defined(VERSION_US) || defined(VERSION_EU)
        {
            int cursorShade;
            if (selection == 0 || selection == 1) {
                cursorShade = menu_pulse_channel(PULSE_CH_R, halfShade);
            } else {
                cursorShade = halfShade;
            }
            draw_sprite(&k_gtos_analog_gauge_cursor_sprite, (unsigned int *)ot, x + gauge_scale_x(v, span) - 3, y + 1, cursorShade);
        }
#else
        if (selection == 0 || selection == 1) {
            halfShade = menu_pulse_channel(PULSE_CH_R, halfShade);
        }
        draw_sprite(&k_gtos_analog_gauge_cursor_sprite, (unsigned int *)ot, x + gauge_scale_x(v, span) - 3, y + 1, halfShade);
#endif
        font_set_face(1);
        font_set_mode(0);
        gauge_draw_band(ot, 0, margin, lo, hi, x, span, y, 5, shade);
        labelX = x + 192;
#if defined(VERSION_US) || defined(VERSION_EU)
        labels = ADJUST_LABELS + 8;
        gauge_draw_labeled_value(ot, (int)labels, labelX, y + 17, margin, shade, selection == 1);
#else
        gauge_draw_labeled_value(ot, (int)k_gtos_jp_ctrl_margin_label, labelX, y + 17, margin, shade, selection == 1);
#endif
        gauge_draw_band(ot, margin, limit, lo, hi, x, span, y, 4, shade);
#if defined(VERSION_US) || defined(VERSION_EU)
        gauge_draw_labeled_value(ot, (int)(labels + 19), labelX, y + 9, limit, shade, selection == 0);
#else
        gauge_draw_labeled_value(ot, (int)k_gtos_jp_ctrl_max_label, labelX, y + 9, limit, shade, selection == 0);
#endif
        {
            short rx1 = x + 255;
            short ry1 = y + 6;
            coords.x0 = x;
            coords.y0 = y + 1;
            coords.x1 = rx1;
            coords.y1 = ry1;
            rect = coords;
        }
        draw_rect_outline((void *)ot, (int *)&rect, 0x02000000);
        {
            short rx0 = x - 1;
            short rx1 = x + 257;
            short ry1 = y + 7;
            coords.x0 = rx0;
            coords.y0 = y;
            coords.x1 = rx1;
            coords.y1 = ry1;
            rect = coords;
        }
        draw_rect_outline((void *)ot, (int *)&rect, menu_gray_color(shade));
        add_tpage_prim((unsigned int *)ot, 512);
    }
}
