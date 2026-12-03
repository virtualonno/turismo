#include "gtos_internal.h"
#include "setting.h"
#include "gt_crt.h"

extern char k_gtmain_mc_other_car_file_txt[];
extern char k_gtmain_mc_missing_parts_txt[];
extern char k_gtmain_mc_can_load_txt[];
extern char k_gtmain_eu_mc_overwrite_txt[];
extern char k_gtmain_eu_mc_cancel_txt[];
extern char k_gtmain_eu_mc_new_file_txt[];
extern char k_gtmain_mc_delete_txt[];
void draw_kanji_string(void *, int, int, unsigned char *);
int kanji_string_width(unsigned char *text);

enum {
    SETTING_SLOT_MISSING_PARTS = -2,
    SETTING_SLOT_OTHER_CAR = -1,
    SETTING_SLOT_CAN_LOAD = 0,
    SETTING_SLOT_OVERWRITE = 1,
    SETTING_SLOT_CANCEL = 2,
    SETTING_SLOT_NEW_FILE = 3
};

enum {
    SETTING_ROW_PULSE_PRIMARY = 0
};

void setting_list_draw_status(int ot, int x, int y, int status)
{
    char *message;

    switch (status) {
    case SETTING_SLOT_MISSING_PARTS:
        message = k_gtmain_mc_missing_parts_txt;
        break;
    case SETTING_SLOT_OTHER_CAR:
        message = k_gtmain_mc_other_car_file_txt;
        break;
    case SETTING_SLOT_CAN_LOAD:
        message = k_gtmain_mc_can_load_txt;
        break;
    case SETTING_SLOT_OVERWRITE:
        message = k_gtmain_eu_mc_overwrite_txt;
        if (g_gtos_setting_delete_mode)
#if defined(VERSION_US) || defined(VERSION_EU)
            message += 53;
#else
            message = k_gtmain_mc_delete_txt;
#endif
        break;
    case SETTING_SLOT_CANCEL:
        message = k_gtmain_eu_mc_cancel_txt;
        break;
    case SETTING_SLOT_NEW_FILE:
    default:
        message = k_gtmain_eu_mc_new_file_txt;
        if (g_gtos_setting_delete_mode)
            message = k_gtmain_empty_text_label;
        break;
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    y -= 2;
#endif
    draw_kanji_string((void *)ot, x - (kanji_string_width((unsigned char *)message) >> 1), y, (unsigned char *)message);
}

typedef union {
    struct { short x0, y0, x1, y1; } s;
    unsigned int words[2];
} RecordLine;

extern char k_gtmain_mc_slot_number_fmt[];
int get_car_name_stub();
int menu_pulse_channel(int, int);
int pack_gray_rgb(int);
void *add_draw_mode(unsigned int *, unsigned short);
void *add_rect_f4(unsigned int *, unsigned int *, unsigned int);
void bmp_font_select(int);
void bmp_font_set_color(unsigned int);
int font_string_width_gtos(int, char *);
int bmp_font_draw_string(int, int, int, int);
void *add_rect_outline(void *, int *, unsigned int);

void setting_list_draw_row(int ot, int x, int y, int brightness, int slot,
                   int dim, int highlight, int alternate)
{
    RecordLine rect;
    char number[32] = { 0 };
    RecordLine bounds;
    char *car;
    char *name;
    int nameY, left;
    int background = brightness;

    if (dim < 0) {
        brightness = background >> 1;
        background >>= 2;
    }
    if (g_gtos_setting_delete_anim && (highlight & 1)) {
        int step = 16 - g_gtos_setting_delete_anim;
        x += step * 16;
        brightness -= brightness * step / 16;
    }
    switch (slot) {
    case -2:
        name = k_gtmain_eu_mc_exit_label;
        { car = k_gtmain_empty_text_label; left = x - (font_string_width_gtos(2, name) >> 1); nameY = y + 4; break; }
    case -1:
        name = k_gtmain_eu_mc_new_file_label;
    
        car = k_gtmain_empty_text_label;
        left = x - (font_string_width_gtos(2, name) >> 1);
        nameY = y + 4;
        break;
    default:
        left = x - 136;
        name = g_gtos_setting_records_ptr[slot].name;
        nameY = y;
        car = (char *)get_car_name_stub(*(unsigned short *)((struct SettingEntry *)name)->data & 0xfff);
        crt_sprintf_gtos_alias(number, k_gtmain_mc_slot_number_fmt, slot + 1);
        break;
    }
    if (highlight) {
        int fade = menu_pulse_channel(SETTING_ROW_PULSE_PRIMARY, brightness);
        int red, green;
        {
            short x0 = x - 144;
            short y0 = y - 1;
            short x1 = x + 143;
            short y1 = y + 28;
            bounds.s.x0 = x0;
            bounds.s.y0 = y0;
            bounds.s.x1 = x1;
            bounds.s.y1 = y1;
            rect = bounds;
        }
        red = (((fade * 63) >> 7) + 127) & 255;
        green = (((fade * 127) >> 7) + 127) & 255;
        add_rect_outline((void *)ot, (int *)rect.words, red | (green << 8) |
                        (green << 16) | 0x02000000);
    }
    bmp_font_set_color(pack_gray_rgb(brightness));
    bmp_font_select(2);
    bmp_font_draw_string(ot, left, nameY, (int)name);
    bmp_font_select(1);
    bmp_font_draw_string(ot, left + 4, y + 18, (int)number);
    if (!alternate) {
        bmp_font_set_color((unsigned char)(brightness >> 2) |
                      ((unsigned char)(brightness >> 1) << 8) |
                      ((unsigned char)brightness << 16));
    } else {
        bmp_font_set_color((unsigned char)brightness |
                      ((unsigned char)(brightness >> 1) << 8) |
                      ((unsigned char)(brightness >> 2) << 16));
    }
    font_string_width_gtos(1, car);
    bmp_font_draw_string(ot, left + 52, y + 18, (int)car);
    {
        short x0 = x - 144;
        short y0 = y;
        short x1 = x + 143;
        short y1 = y + 27;
        bounds.s.x0 = x0;
        bounds.s.y0 = y0;
        bounds.s.x1 = x1;
        bounds.s.y1 = y1;
        rect = bounds;
    }
    if (!alternate) {
        add_rect_f4((unsigned int *)ot, rect.words, ((unsigned char)((background * 79) >> 7) << 8) |
                       ((unsigned char)((background * 95) >> 7) << 16) | 0x02000000);
    } else {
        add_rect_f4((unsigned int *)ot, rect.words, (unsigned char)((background * 79) >> 7) |
                       ((unsigned char)((background * 47) >> 7) << 8) | 0x02000000);
    }
    add_draw_mode((unsigned int *)ot, 544);
}
