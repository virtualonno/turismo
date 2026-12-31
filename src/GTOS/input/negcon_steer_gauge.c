#include "font/font_glyph.h"
#include "gt_config.h"
#include "graphics/screen_rect.h"
#include "graphics/texture_sprite.h"
#include "../gtos_internal.h"
#include "screens/screens_decls.h"
#include "../gtos_data_externs.h"

#if GT_LOCALE_US
#define GAUGE_LABELS g_gtos_us_ctrl_steering_label
#define GAUGE_SUBLABELS g_gtos_us_ctrl_gauge_sublabels
#elif GT_LOCALE_EU
#define GAUGE_LABELS g_gtos_eu_ctrl_steering_label
#define GAUGE_SUBLABELS g_gtos_eu_ctrl_gauge_sublabels
#else
#define GAUGE_LABELS k_gtos_jp_ctrl_handle_label
#endif

#if GT_LOCALE_WEST
#define NEGCON_NOT_AVAIL_LABEL(base) ((int)((base) + 204))
#else
#define NEGCON_NOT_AVAIL_LABEL(base) ((int)k_gtos_jp_ctrl_not_avail_label)
#endif

void negcon_draw_steer_capture_gauge(int value, int lo, int hi, int ot, int x, int y, int shade, int reference)
{
    ScreenRect rect;
    ScreenRect coords;
    int halfShade;
    int span;
    char *labels;

    font_set_face(FONT_FACE_12);
    font_set_mode(0);
    halfShade = shade >> 1;
    font_set_tint(menu_palette_color(7, halfShade));
    span = hi - lo;
    labels = GAUGE_LABELS;
    draw_spaced_text(ot, x, y + 14, (int)labels, 0);
    if (value < 0) {
        font_set_tint(menu_gray_color(halfShade));
        draw_spaced_text(ot, x + 128, y + 14, NEGCON_NOT_AVAIL_LABEL(labels), 0);
    } else {
        short top;
        short y1;
        short tx, ty;
        int v;

        value = clamp_int(value, lo, hi);
        v = value - lo;
        tx = x + gauge_scale_x(v, span);
        top = y;
        y1 = y + 1;
        coords.x0 = tx;
        coords.y0 = y1;
        tx = x + gauge_scale_x(v, span);
        ty = y + 6;
        coords.x1 = tx;
        coords.y1 = ty;
        rect = coords;
        draw_sprite(&k_gtos_analog_gauge_cursor_sprite, (unsigned int *)ot, x + gauge_scale_x(v, span) - 3, y + 1, halfShade);
        if (reference >= 0) {
            int rv = clamp_int(reference, lo, hi) - lo;
            tx = x + gauge_scale_x(rv, span);
            coords.x0 = tx;
            coords.y0 = y1;
            tx = x + gauge_scale_x(rv, span);
            ty = y + 6;
            coords.x1 = tx;
            coords.y1 = ty;
            rect = coords;
            draw_rect_poly((unsigned int *)ot, (unsigned int *)&rect, menu_palette_color(19, shade));
        }
        {
            short rx0 = x - 1;
            short rx1 = x + 257;
            short ry1 = y + 7;
            coords.x0 = rx0;
            coords.x1 = rx1;
            coords.y1 = ry1;
            coords.y0 = top;
            rect = coords;
        }
        draw_rect_outline((unsigned int *)ot, (int *)&rect, menu_gray_color(shade));
        add_tpage_prim((unsigned int *)ot, 512);
    }
}

#if GT_LOCALE_WEST
#define GAUGE_COORD_TYPE int
#define STEER_BEGIN_BANDS(s_center, labelX, x) \
    (s_center) = GAUGE_SUBLABELS; \
    (labelX) = (x) + 192
#define STEER_CENTER_LABEL(s) ((int)(s))
#define STEER_MARGIN_LABEL(s) ((int)((s) + 8))
#define STEER_MAX_LABEL(s)    ((int)((s) + 27))
#else
#define GAUGE_COORD_TYPE short
#define STEER_BEGIN_BANDS(s_center, labelX, x) ((void)(s_center))
#define STEER_CENTER_LABEL(s) ((int)k_gtos_jp_ctrl_center_label)
#define STEER_MARGIN_LABEL(s) ((int)k_gtos_jp_ctrl_margin_label)
#define STEER_MAX_LABEL(s)    ((int)k_gtos_jp_ctrl_max_label)
#endif

/* Plots the 256-pixel steering axis gauge with live cursor sprite, captured travel bounds, center tick, and active dead-zone/limit markers. */
void negcon_draw_steer_gauge(int value, int lo, int hi, int center, int margin, int limit,
                   int ot, int x, int y, int shade, int selection, int lower, int upper)
{
    ScreenRect rect;
    ScreenRect coords;
    int span;
    int halfShade;
    int labelY;
    char *s_handle;

    font_set_face(FONT_FACE_12);
    font_set_mode(0);
    halfShade = shade >> 1;
    font_set_tint(menu_palette_color(7, halfShade));
    labelY = y + 14;
    span = hi - lo;
    s_handle = GAUGE_LABELS;
    draw_spaced_text(ot, x, labelY, (int)s_handle, 0);
    if (value < 0) {
        font_set_tint(menu_gray_color(halfShade));
        draw_spaced_text(ot, x + 128, labelY, NEGCON_NOT_AVAIL_LABEL(s_handle), 0);
    } else {
        int cursorShade;
        int centerOffset;
        int labelX;
        GAUGE_COORD_TYPE lineX;
        short lineY;
        GAUGE_COORD_TYPE cx;
        int centerX;
        short top;
        int centerY;
        int lineShade;
        int marginLo, marginHi;
        short tx, ty;
        int v;
        char *s_center;

        value = clamp_int(value, lo, hi);
        v = value - lo;
        tx = x + gauge_scale_x(v, span);
        ty = y + 1;
        coords.x0 = tx;
        coords.y0 = ty;
        tx = x + gauge_scale_x(v, span);
        ty = y + 6;
        coords.x1 = tx;
        coords.y1 = ty;
        rect = coords;
        if ((selection == 0) | (selection == 1 || selection == 2)) {
            cursorShade = menu_pulse_channel(PULSE_CH_R, halfShade);
        } else {
            cursorShade = halfShade;
        }
        draw_sprite(&k_gtos_analog_gauge_cursor_sprite, (unsigned int *)ot, x + gauge_scale_x(v, span) - 3, y + 1, cursorShade);
        if (lower > 0) {
            int lv = clamp_int(lower, lo, hi) - lo;
            coords.x0 = x;
            coords.y0 = y + 1;
            tx = x + gauge_scale_x(lv, span) - 1;
            ty = y + 6;
            coords.x1 = tx;
            coords.y1 = ty;
            rect = coords;
            draw_rect_poly((unsigned int *)ot, (unsigned int *)&rect, menu_palette_color(19, shade));
        }
        if (upper > 0) {
            value = gauge_scale_x(clamp_int(upper, lo, hi) - lo, span);
            if (256 - value > 0) {
                short x0, x1, y1_;
                x0 = x + value + 1;
                x1 = (x + value + 1) + (256 - value) - 1;
                y1_ = y + 6;
                coords.y0 = y + 1;
                coords.x0 = x0;
                coords.x1 = x1;
                coords.y1 = y1_;
                rect = coords;
                draw_rect_poly((unsigned int *)ot, (unsigned int *)&rect, menu_palette_color(19, shade));
            }
        }
        font_set_face(FONT_FACE_8);
        font_set_mode(0);
        centerOffset = center - lo;
#if GT_LOCALE_WEST
        lineX = x + 180;
        centerX = x + gauge_scale_x(centerOffset, span);
        top = y;
        coords.x0 = lineX;
        coords.x1 = lineX;
        lineY = y + 12;
        centerY = y + 14;
        coords.y0 = centerY;
        coords.y1 = lineY;
#else
        labelX = x + 192;
        centerX = x + gauge_scale_x(centerOffset, span);
        top = y;
        lineX = labelX;
        coords.x0 = lineX;
        coords.x1 = lineX;
        lineY = y + 12;
        centerY = y + 14;
        coords.y1 = lineY;
        coords.y0 = centerY;
#endif
        rect = coords;
        lineShade = shade >> 1;
        add_line_f2((unsigned int *)ot, (unsigned int *)&rect, menu_palette_color(6, lineShade));
        coords.x0 = lineX;
        coords.y0 = lineY;
        coords.x1 = centerX;
        coords.y1 = lineY;
        rect = coords;
        add_line_f2((unsigned int *)ot, (unsigned int *)&rect, menu_palette_color(6, lineShade));
        cx = centerX;
        coords.x0 = cx;
        coords.y0 = lineY;
        coords.x1 = cx;
        coords.y1 = y + 8;
        rect = coords;
        add_line_f2((unsigned int *)ot, (unsigned int *)&rect, menu_palette_color(6, lineShade));
        tx = x + gauge_scale_x(centerOffset, span);
        ty = y + 1;
        coords.x0 = tx;
        coords.y0 = ty;
        tx = x + gauge_scale_x(centerOffset, span);
        ty = y + 2;
        coords.x1 = tx;
        coords.y1 = ty;
        rect = coords;
        draw_rect_poly((unsigned int *)ot, (unsigned int *)&rect, menu_palette_color(6, shade));
        STEER_BEGIN_BANDS(s_center, labelX, x);
        gauge_draw_labeled_value(ot, STEER_CENTER_LABEL(s_center), labelX, centerY, center - 128, shade, selection == 0);
        marginLo = center - margin;
        marginHi = center + margin;
        gauge_draw_band(ot, marginLo, marginHi, lo, hi, x, span, y, 5, shade);
        gauge_draw_labeled_value(ot, STEER_MARGIN_LABEL(s_center), labelX, y + 30, margin, shade, selection == 2);
        gauge_draw_band(ot, marginHi, center + limit, lo, hi, x, span, y, 4, shade);
        gauge_draw_band(ot, center - limit, marginLo, lo, hi, x, span, y, 4, shade);
        gauge_draw_labeled_value(ot, STEER_MAX_LABEL(s_center), labelX, y + 22, limit, shade, selection == 1);
        {
            short rx0 = x - 1;
            short rx1 = x + 257;
            short ry1 = y + 7;
            coords.x0 = rx0;
            coords.x1 = rx1;
            coords.y1 = ry1;
            coords.y0 = top;
            rect = coords;
        }
        draw_rect_outline((unsigned int *)ot, (int *)&rect, menu_gray_color(shade));
        add_tpage_prim((unsigned int *)ot, 512);
    }
}
