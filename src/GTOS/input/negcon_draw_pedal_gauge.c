#include "font/font_glyph.h"
#include "gt_config.h"
#include "graphics/texture_sprite.h"
#include "graphics/screen_rect.h"
#include "../gtos_internal.h"
#include "screens/screens_decls.h"

#if GT_LOCALE_US
#define ADJUST_LABELS g_gtos_us_ctrl_gauge_sublabels
#elif GT_LOCALE_EU
#define ADJUST_LABELS g_gtos_eu_ctrl_gauge_sublabels
#endif

#if GT_LOCALE_WEST
#define PEDAL_NOT_AVAIL_LABEL ((int)(ADJUST_LABELS + 236))
#define PEDAL_DRAW_BANDS(ot, x, y, lo, hi, span, margin, limit, labelX, shade, selection) \
    { \
        char *labels = ADJUST_LABELS + 8; \
        gauge_draw_labeled_value((ot), (int)labels, (labelX), (y) + 17, (margin), (shade), (selection) == 1); \
        gauge_draw_band((ot), (margin), (limit), (lo), (hi), (x), (span), (y), 4, (shade)); \
        gauge_draw_labeled_value((ot), (int)(labels + 19), (labelX), (y) + 9, (limit), (shade), (selection) == 0); \
    }
#else
#define PEDAL_NOT_AVAIL_LABEL ((int)k_gtos_jp_ctrl_not_avail_label)
#define PEDAL_DRAW_BANDS(ot, x, y, lo, hi, span, margin, limit, labelX, shade, selection) \
    { \
        gauge_draw_labeled_value((ot), (int)k_gtos_jp_ctrl_margin_label, (labelX), (y) + 17, (margin), (shade), (selection) == 1); \
        gauge_draw_band((ot), (margin), (limit), (lo), (hi), (x), (span), (y), 4, (shade)); \
        gauge_draw_labeled_value((ot), (int)k_gtos_jp_ctrl_max_label, (labelX), (y) + 9, (limit), (shade), (selection) == 0); \
    }
#endif

void negcon_draw_pedal_gauge(int value, int lo, int hi, int margin, int limit,
                   int ot, int x, int y, int shade, int selection, char *label)
{
    ScreenRect rect;
    ScreenRect coords;
    int span;
    int halfShade;
    int labelY;

    font_set_face(FONT_FACE_12);
    font_set_mode(0);
    halfShade = shade >> 1;
    font_set_tint(menu_palette_color(7, halfShade));
    labelY = y + 9;
    span = hi - lo;
    draw_spaced_text(ot, x, labelY, (int)label, 0);
    if (value < 0) {
        font_set_tint(menu_gray_color(halfShade));
        draw_spaced_text(ot, x + 128, labelY, PEDAL_NOT_AVAIL_LABEL, 0);
    } else {
        int labelX;
        int v;
        int cursorShade;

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
#if GT_LOCALE_WEST
        if (selection == 0 || selection == 1) {
            cursorShade = menu_pulse_channel(PULSE_CH_R, halfShade);
        } else {
            cursorShade = halfShade;
        }
#else
        if (selection == 0 || selection == 1) {
            halfShade = menu_pulse_channel(PULSE_CH_R, halfShade);
        }
        cursorShade = halfShade;
#endif
        draw_sprite(&k_gtos_analog_gauge_cursor_sprite, (unsigned int *)ot, x + gauge_scale_x(v, span) - 3, y + 1, cursorShade);
        font_set_face(FONT_FACE_8);
        font_set_mode(0);
        gauge_draw_band(ot, 0, margin, lo, hi, x, span, y, 5, shade);
        labelX = x + 192;
        PEDAL_DRAW_BANDS(ot, x, y, lo, hi, span, margin, limit, labelX, shade, selection);
        {
            short rx1 = x + 255;
            short ry1 = y + 6;
            coords.x0 = x;
            coords.y0 = y + 1;
            coords.x1 = rx1;
            coords.y1 = ry1;
            rect = coords;
        }
        draw_rect_outline((unsigned int *)ot, (int *)&rect, 0x02000000);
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
        draw_rect_outline((unsigned int *)ot, (int *)&rect, menu_gray_color(shade));
        add_tpage_prim((unsigned int *)ot, 512);
    }
}
