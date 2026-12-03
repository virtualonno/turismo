/* Puts the setting slider list back on its first setting. */
#include "setting_slider.h"
#include "gtmain_internal.h"

void setting_slider_reset(SettingSliderList *menu)
{
    menu->cursor = 0;
    menu->prev_cursor = 0;
    menu->scroll_dir = SLIDER_SCROLL_NONE;
}

void menu_set_fade_speed();
int menu_step_cursor(unsigned short buttons, int value, int count, int dec_mask, int inc_mask, int sound, int wrap);

struct MenuSetting {
    int label;
    short min;
    short max;
    short value;
    short reserved[3];
};

struct SettingsMenu {
    char count;
    char selected;
    char reserved[2];
    struct MenuSetting *settings;
    char pad;
    char previous;
};

struct SettingsInput {
    unsigned short unused;
    unsigned short held;
    unsigned short buttons;
    unsigned short unused2;
    unsigned short repeat;
};

int setting_slider_input(struct SettingsMenu *menu, struct SettingsInput *input)
{
    int result = -1;
    int changed = 0;
    struct MenuSetting *setting;
    int step;
    unsigned short buttons;
    int min, max, value;
    unsigned short held;

    value = menu->selected;
    setting = &menu->settings[value];
    menu->previous = value;
    buttons = input->buttons;
    step = 0;
    if (buttons & 0x6000) {
        result = -3;
    } else if (buttons & 0x9000) {
        result = -2;
    } else {
        min = setting->min;
        max = setting->max;
        value = setting->value;
        if (max - min > 0) {
            menu_set_fade_speed(2);
            buttons = input->buttons | input->repeat;
            held = input->held;
            if (held & 0x400) {
                step = 1;
                if (held & 0x80)
                    step = 10;
            } else if (buttons & 0x80) {
                step = 1;
            }
            value -= step;
            if (value < min)
                value = min;
            changed += step;
            step = 0;
            if (held & 0x800) {
                step = 1;
                if (held & 0x20)
                    step = 10;
            } else if (buttons & 0x20) {
                step = 1;
            }
            value += step;
            if (value > max)
                value = max;
            changed += step;
            setting->value = value;
        }
        if (changed == 0) {
            value = menu->selected;
            buttons = input->buttons | input->repeat;
            menu->selected = menu_step_cursor(buttons, value, menu->count, 0x10, 0x40, 0, 0);
        }
    }
    return result;
}

typedef union {
    struct { short left, top, right, bottom; } edge;
    unsigned int words[2];
} MeterRect;

extern char k_gtos_front_icon7_tpage;
extern unsigned int k_gtos_front_icon7_wh, k_gtos_front_icon7_uv;
extern int font_text_width_spaced_gtos_us(int face, char *text, int spacing);
extern int draw_spaced_text(int, int, int, int, int);
extern void font_set_tint(int);
extern void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);
extern void *add_tpage_prim(void *, unsigned short);
extern void *draw_rect_outline(void *ot, const void *rect, unsigned int color);
extern void *add_sprite_prim(void *, unsigned int, unsigned int, unsigned int, unsigned int);

static __inline__ void SetMeterRect(MeterRect *rect, short left, short top, short right, short bottom)
{
    rect->edge.left = left;
    rect->edge.top = top;
    rect->edge.right = right;
    rect->edge.bottom = bottom;
}

void setting_slider_row_draw(unsigned int *ot, short *meter, int x, int y, int intensity, int shaded)
{
    MeterRect left, right, bar, rect;
    const char *label;
    int value, range, pos, low, high;
    unsigned int fill = 0;
    unsigned int outline;
    int shade;
    int t;
    unsigned int gray;

    /* meter is a SettingSlider (setting_slider.h) read as shorts; kept: through the
       record the label load falls behind the rect stores and the bytes differ. */
    label = *(char **)meter;
    SetMeterRect(&rect, x, y + 17, x + 71, y + 22);
    left = rect;
    SetMeterRect(&rect, x + 72, y, x + 287, y + 22);
    right = rect;
    high = meter[3];
    low = meter[2];
    value = meter[4];
    range = high - low;
    outline = 0;
    if (range > 0) {
        pos = (value - low) * 79 / range;
        t = pos + 189;
        SetMeterRect(&rect, x + t, y + 12, x + t + 2, y + 17);
        bar = rect;
        t = menu_palette_color_gtmain(3, intensity);
        outline = 1;
        draw_rect_poly(ot, &bar, t);
    }
    shade = intensity >> 1;
    if (outline) {
        gray = (unsigned char)shade;
        add_sprite_prim(ot + 1, (unsigned short)(x + 166) | ((y + 4) << 16), k_gtos_front_icon7_uv, k_gtos_front_icon7_wh, gray | (gray << 8) | (gray << 16) | 0x1000000);
        add_tpage_prim(ot + 1, (char)(k_gtos_front_icon7_tpage | 32) | 512);
    }
    if (!shaded) {
        outline = menu_gray_color(intensity);
        shade = menu_gray_color(shade);
    } else {
        shade = menu_pulse_channel_gtmain(PULSE_CH_R, intensity);
        shade = (unsigned char)(shade >> 1);
        if (outline) {
            outline = menu_pulse_channel_gtmain(PULSE_CH_R, intensity);
            outline &= 0xff;
            SetMeterRect(&rect, x + 190, y + 14, x + 269, y + 15);
            bar = rect;
            draw_rect_poly(ot, &bar, outline);
        }
        fill = menu_palette_color_gtmain(4, intensity >> 2);
        draw_rect_poly(ot + 1, &left, fill);
        draw_rect_poly(ot + 1, &right, fill);
        outline = menu_palette_color_gtmain(4, intensity);
    }
    tune_value_sprites_draw(ot, x + 134, y + 3, intensity, value - meter[6], ((char *)meter)[10], ((unsigned char *)meter)[11] >> 4);
    t = (font_text_width_spaced_gtos_us(2, (int)label, 0) >> 1) - 36;
    pos = x - t;
    font_set_tint(shade);
    draw_spaced_text((int)ot, pos, y, (int)label, 0);
    SetMeterRect(&rect, x + 1, y + 18, x + 286, y + 21);
    bar = rect;
    draw_rect_poly(ot, &bar, fill);
    draw_rect_outline(ot, &left, outline);
    draw_rect_outline(ot, &right, outline);
}
