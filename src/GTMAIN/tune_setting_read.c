#include <sys/types.h>
#include <stdio.h>
#include "tune_setting.h"
#include "gtmain_internal.h"
#include "scroll_menu.h"
#include "gt_screen_descriptor.h"
#include "race_font.h"
/* Setup screen: runs the load routine of a category's setting. */

void setup_invoke_handler(void (*fn)(void));

int tune_setting_read(int category, int index)
{
    void (*load)(void);

    switch (category) {
    case TUNE_SUSPENSION:
        load = k_gtmain_setup_suspension_read_cbs[index].read;
        break;
    case TUNE_ENGINE:
        load = k_gtmain_setup_engine_read_cbs[index].read;
        break;
    case TUNE_AERO: default:
        load = k_gtmain_setup_aero_read_cb[index].read;
        break;
    }
    setup_invoke_handler(load);
    return 0;
}

/* Setup screen: runs the save routine of a category's setting, then rebuilds the player's car spec. */

void rebuild_player_car_spec(void);

int tune_setting_write(int category, int index)
{
    void (*save)(void);

    switch (category) {
    case TUNE_SUSPENSION:
        save = k_gtmain_setup_suspension_read_cbs[index].write;
        break;
    case TUNE_ENGINE:
        save = k_gtmain_setup_engine_read_cbs[index].write;
        break;
    case TUNE_AERO: default:
        save = k_gtmain_setup_aero_read_cb[index].write;
        break;
    }
    setup_invoke_handler(save);
    rebuild_player_car_spec();
    return 0;
}

extern char g_gtmain_owned_parts_table[];

void tune_car_info_init(void)
{
    g_gtmain_tune_car_record_ptr = (int)(char *)&g_gtmain_player_car_records;
    g_gtmain_tune_owned_parts_ptr = (int)g_gtmain_owned_parts_table;
    *(int *)&g_gtmain_tune_car_spec_ptr = (int)g_gtmain_car_specs;
    printf((int)"car information address ok.\n");
}

extern struct TuneSpriteEntry g_gtmain_tuning_digit_and_cursor_sprites[];
void add_sprite_prim(int, int, int, int, int);

void tune_number_sprite_draw(int ot, int x, int y, int sprite_idx, int color)
{
    int xy = (x & 0xffff) | (y << 16);
    struct TuneSpriteEntry *s = &g_gtmain_tuning_digit_and_cursor_sprites[sprite_idx];
    add_sprite_prim(ot, xy, s->fc, s->f8, color);
}

typedef struct {
    int f0, f4, f8, fc;
} NumberSprite;
extern NumberSprite g_gtmain_frontend_icon_sprites[];
extern int fixed_number_text_width(int, char *);
extern void draw_fixed_number_text(void *, int, int, unsigned char *, int);
extern void *add_tpage_prim(unsigned int *, unsigned short);


void tune_value_sprites_draw(unsigned int *ot, int x, int y, int shade, int value, int places, int icon)
{
    char digits[16];
    int color;
    int len;
    int quotient;
    int i;
    int tile;
    int px;
    char *p;
    NumberSprite *s;

    i = shade >> 1;
    color = (i & 0xff) | ((i & 0xff) << 8) | ((i & 0xff) << 16) | 0x1000000;
    while (places < 0) {
        value *= 10;
        places++;
    }
    quotient = value / 10;
    len = 0;
    do {
        int digit = value - quotient * 10;
        value /= 10;
        quotient = value / 10;
        digits[len] = digit;
    } while (value != 0 && ++len < 16);
    switch (icon) {
    case 4:
        px = x;
        tile = 15;
        break;
    case 2:
        px = x - 2;
        tile = 13;
        break;
    case 1:
        px = x;
        tile = 12;
        break;
    case 3:
        px = x - 2;
        tile = 14;
        break;
    case 5:
        px = x;
        tile = 16;
        break;
    case 0:
    default:
        goto draw;
    }
    s = &g_gtmain_frontend_icon_sprites[tile];
    add_sprite_prim(ot, (px & 0xffff) | (y << 16), s->fc, s->f8, color);
    x -= 10;
draw:
    i = 0;
    if (i <= len) {
        p = digits;
        do {
            tune_number_sprite_draw((int)ot, x, y, *p, color);
            x -= 14;
            places--;
            if (places == 0) {
                tune_number_sprite_draw((int)ot, x + 4, y, 10, color);
                x -= 6;
                if (i == len) {
                    tune_number_sprite_draw((int)ot, x, y, 0, color);
                    x -= 14;
                }
            }
            p++;
        } while (++i <= len);
    }
    while (places > 0) {
        tune_number_sprite_draw((int)ot, x, y, 0, color);
        x -= 14;
        places--;
        if (places == 0) {
            tune_number_sprite_draw((int)ot, x + 4, y, 10, color);
            x -= 6;
            tune_number_sprite_draw((int)ot, x, y, 0, color);
            x -= 14;
        }
    }
    add_tpage_prim(ot, 552);
}

void tune_value_text_draw(unsigned int *ot, int x, int y, int value, int places, int icon, unsigned char shade, int align)
{
    char text[18];
    int color;
    int len, quotient;
    int tile;
    int iconX;
    NumberSprite *sprite;
    unsigned int component = shade;

    text[17] = '\0';
    color = component | (component << 8) | (component << 16) | 0x1000000;
    while (places < 0) {
        value *= 10;
        places++;
    }
    quotient = value / 10;
    len = 0;
    do {
        int biased = value + '0';
        int digit = biased - quotient * 10;
        value /= 10;
        quotient = value / 10;
        places--;
        text[16 - len] = digit;
        if (places == 0) {
            len++;
            text[16 - len] = '.';
        }
    } while (value != 0 && ++len < 16);
    while (places > 0) {
        len++;
        text[16 - len] = '0';
        places--;
        if (places == 0) {
            len++;
            text[16 - len] = '.';
        }
    }
    if (places == 0) {
        len++;
        text[16 - len] = '0';
    }
    if (align == 1) {
        draw_fixed_number_text(ot, x, y, (unsigned char *)&text[16 - len], align);
    } else {
        char *str = &text[16 - len];
        draw_fixed_number_text(ot, x - fixed_number_text_width(align, str), y, (unsigned char *)str, align);
    }
    switch (icon) {
    case 4:
        iconX = x - 4;
        tile = 15;
        break;
    case 2:
        iconX = x - 6;
        tile = 13;
        break;
    case 1:
        iconX = x - 4;
        tile = 12;
        break;
    case 3:
        iconX = x - 6;
        tile = 14;
        break;
    case 5:
        iconX = x - 6;
        tile = 16;
        break;
    case 0:
    default:
        goto done;
    }
    sprite = &g_gtmain_frontend_icon_sprites[tile];
    add_sprite_prim(ot, (unsigned short)iconX | (y << 16), sprite->fc, sprite->f8, color);
done:
    add_tpage_prim(ot, 552);
}

extern int g_gtmain_pit_font_clut_b;
void draw_bitmap_font_text(int ot, int text, int x, int y, unsigned short clut, int shade);
int bitmap_font_text_width(unsigned char *text);

int font_text_width_spaced_gtos_us(int face, char *text, int spacing);
int draw_spaced_text(int, int, int, int, int);
void font_set_face(int);
void font_set_mode(int);
void font_set_tint(unsigned int);

void tune_help_text_draw(int ot, int text, int x, int y, int shade)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    int offset = (font_text_width_spaced_gtos_us(2, text, 0) >> 1) - 160;

    x -= offset;
    y += 192;
    shade >>= 1;
    font_set_face(RACE_FONT_12);
    font_set_mode(2);
    shade &= 0xff;
    font_set_tint(shade | (shade << 8) | (shade << 16));
    draw_spaced_text(ot, x, y - 1, text, 0);
#else
    int offset = (bitmap_font_text_width(text) >> 1) - 160;

    x -= offset;
    y += 190;
    draw_bitmap_font_text(ot, text, x, y, *(unsigned short *)&g_gtmain_pit_font_clut_b, shade);
#endif
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_str_pit_start_qualify[];
extern char k_gtmain_str_machine_setting[];
extern char k_gtmain_str_pit_test_run[];
extern char k_gtmain_pit_str_entry_list[];
extern char k_gtmain_str_menu_exit[];
extern char k_gtmain_pit_str_set_up[];
extern char k_gtmain_pit_str_change_parts[];
extern char k_gtmain_pit_str_save_setting[];
extern char k_gtmain_pit_str_load_setting[];
extern char k_gtmain_jp_help_start_qualify[];
extern char k_gtmain_jp_help_pit_setting[];
extern char k_gtmain_jp_help_test_run[];
extern char k_gtmain_jp_help_entry_list[];
extern char k_gtmain_jp_help_exit_race[];
extern char k_gtmain_jp_help_setup[];
extern char k_gtmain_jp_help_change_parts[];
extern char k_gtmain_jp_help_save_setting[];
extern char k_gtmain_jp_help_load_setting[];
extern char k_gtmain_jp_help_setting_return[];
extern char k_gtmain_pit_str_return[];
extern char k_gtmain_jp_qualify_pit_title[];
#else
extern char k_gtmain_mc_files_free_fmt[], g_rpl_lbl_4[], g_gtmain_pitmenu_locale_text_bank[];
extern char k_gt_tune_desc_default_parts[], k_gtmain_mc_load_setting_title[];
#endif
int tune_pit_input(void);
int tune_pit_draw(int, int, int, int, int);
int tune_pit_init(void);
int menu_screen_noop(void);

#if defined(VERSION_US) || defined(VERSION_EU)
struct ScrollMenuItem tune_pit_items[5] = {
    { 12, 4, k_gtmain_mc_files_free_fmt + 0x42 }, { 12, 0, k_gtmain_mc_files_free_fmt + 0x30 },
    { 12, 11, k_gtmain_mc_files_free_fmt + 0x12 }, { 12, 23, k_gtmain_mc_files_free_fmt + 0x85 },
    { 12, 22, g_rpl_lbl_4 },
};
struct ScrollMenu tune_pit_menu = { 5, 0, 5, 6, tune_pit_items, 1, 13, 5, 1, 0 };
char *tune_pit_help[5] = {
    k_gt_tune_desc_default_parts + 0x63, k_gt_tune_desc_default_parts + 0x52, k_gt_tune_desc_default_parts + 0x17,
    k_gt_tune_desc_default_parts + 0xeb, k_gt_tune_desc_default_parts + 0xd7,
};
struct ScrollMenuItem tune_file_items[5] = {
    { 12, 9, k_gtmain_mc_files_free_fmt + 0xb6 }, { 12, 10, k_gtmain_mc_files_free_fmt + 0xc8 },
    { 12, 4, k_gtmain_mc_files_free_fmt + 0xe1 }, { 12, 5, k_gtmain_mc_files_free_fmt + 0xfd },
    { 12, 22, k_gtmain_mc_files_free_fmt + 0x119 },
};
struct ScrollMenu tune_file_menu = { 5, 0, 5, 6, tune_file_items, 1, 13, 5, 1, 0 };
char *tune_file_help[5] = {
    k_gt_tune_desc_default_parts + 0x38, k_gt_tune_desc_default_parts + 0x25, k_gt_tune_desc_default_parts + 0x7b,
    k_gt_tune_desc_default_parts + 0x9c, k_gtmain_mc_load_setting_title + 0x16,
};
struct GTScreenDescriptor tune_pit_screen = {
    0x200, g_gtmain_pitmenu_locale_text_bank + 0x26, tune_pit_input, tune_pit_draw, tune_pit_init, menu_screen_noop, 23,
};
#else
struct ScrollMenuItem tune_pit_items[5] = {
    { 12, 4, k_gtmain_str_pit_start_qualify },
    { 12, 11, k_gtmain_str_machine_setting },
    { 12, 0, k_gtmain_str_pit_test_run },
    { 12, 23, k_gtmain_pit_str_entry_list },
    { 12, 22, k_gtmain_str_menu_exit },
};
struct ScrollMenu tune_pit_menu = { 5, 0, 5, 6, tune_pit_items, 1, 13, 5, 1, 0 };
char *tune_pit_help[5] = { k_gtmain_jp_help_start_qualify, k_gtmain_jp_help_pit_setting, k_gtmain_jp_help_test_run, k_gtmain_jp_help_entry_list, k_gtmain_jp_help_exit_race };
struct ScrollMenuItem tune_file_items[5] = {
    { 12, 9, k_gtmain_pit_str_set_up },
    { 12, 10, k_gtmain_pit_str_change_parts },
    { 12, 4, k_gtmain_pit_str_save_setting },
    { 12, 5, k_gtmain_pit_str_load_setting },
    { 12, 22, k_gtmain_pit_str_return },
};
struct ScrollMenu tune_file_menu = { 5, 0, 5, 6, tune_file_items, 1, 13, 5, 1, 0 };
char *tune_file_help[5] = { k_gtmain_jp_help_setup, k_gtmain_jp_help_change_parts, k_gtmain_jp_help_save_setting, k_gtmain_jp_help_load_setting, k_gtmain_jp_help_setting_return };
struct GTScreenDescriptor tune_pit_screen = {
    0x200, k_gtmain_jp_qualify_pit_title, tune_pit_input, tune_pit_draw, tune_pit_init, menu_screen_noop, 23,
};
#endif
asm("\t.globl g_gtmain_pit_menu_start_label_ptr\ng_gtmain_pit_menu_start_label_ptr = tune_pit_items + 4\n");
#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl g_gtmain_pit_menu_setting_row_flags\ng_gtmain_pit_menu_setting_row_flags = tune_pit_items + 16\n");
#else
asm("\t.globl g_gtmain_pit_menu_setting_row_flags\ng_gtmain_pit_menu_setting_row_flags = tune_pit_items + 8\n");
#endif
asm("\t.globl g_gtmain_pit_menu_grid_label_ptr\ng_gtmain_pit_menu_grid_label_ptr = tune_pit_items + 28\n");
asm("\t.globl g_gtmain_pit_menu_grid_help_ptr\ng_gtmain_pit_menu_grid_help_ptr = tune_pit_help + 12\n");
asm("\t.globl g_gtmain_pit_menu_exit_help_ptr\ng_gtmain_pit_menu_exit_help_ptr = tune_pit_help + 16\n");
asm("\t.globl g_gtmain_tune_file_return_label_ptr\ng_gtmain_tune_file_return_label_ptr = tune_file_items + 36\n");
asm("\t.globl g_gtmain_tune_file_menu_cursor\ng_gtmain_tune_file_menu_cursor = tune_file_menu + 1\n");
asm("\t.globl g_gtmain_pit_screen_title_ptr\ng_gtmain_pit_screen_title_ptr = tune_pit_screen + 4\n");
asm("\t.globl g_gtmain_pit_scroll_menu\ng_gtmain_pit_scroll_menu = tune_pit_menu\n");
asm("\t.globl g_gtmain_pit_menu_help_texts\ng_gtmain_pit_menu_help_texts = tune_pit_help\n");
asm("\t.globl g_gtmain_tune_file_scroll_menu\ng_gtmain_tune_file_scroll_menu = tune_file_menu\n");
asm("\t.globl k_gtmain_tune_file_help_texts\nk_gtmain_tune_file_help_texts = tune_file_help\n");
asm("\t.globl g_gtmain_pit_screen_desc\ng_gtmain_pit_screen_desc = tune_pit_screen\n");

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_replay_str_test_course[];
#endif
/* Draws the first car's name and the course name as two centred text lines. */

extern unsigned char current_course;
extern short g_gtmain_player_car_ids[];
extern unsigned char g_gtmain_active_event_kind;
char *strip_arcade_course_prefix(char *name);
int menu_palette_color_gtmain(int index, int level);
int car_name_by_index(int car_index);
int course_name_by_index(int course_index);

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_test_course[];
#endif

void draw_car_course_names(int ot, int x, int y, int shade)
{
    int color;
    int car;
    int car_name;
    int course_name;
    int name;
    int center = 160;

    font_set_face(RACE_FONT_8);
    font_set_mode(0);
    color = menu_palette_color_gtmain(7, shade >> 1);
    font_set_tint(color);
    car = g_gtmain_player_car_ids[0];
    car_name = car_name_by_index(car);
    draw_spaced_text(ot, x - ((font_text_width_spaced_gtos_us(1, car_name, 0) >> 1) - center), y + 0x2c, car_name, 0);
    course_name = course_name_by_index(current_course);
    name = strip_arcade_course_prefix(course_name);
    if (g_gtmain_active_event_kind == 5) {
#if defined(VERSION_US) || defined(VERSION_EU)
        name = (int)g_gtmain_str_test_course;
#else
        name = (int)k_gtmain_replay_str_test_course;
#endif
    }
    draw_spaced_text(ot, x - ((font_text_width_spaced_gtos_us(1, name, 0) >> 1) - center), y + 0x34, name, 0);
}
