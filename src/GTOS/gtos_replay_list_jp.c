/* Replay loader, usage bar renderer, and replay list screen. */
#include "gt_config.h"
#if GT_LOCALE_JP
#include <stdio.h>
#define GTOS_REPLAY_JOINED
#include "load_replay.c"
#include "replay_usage_bar_draw.c"
/* Japan replay list: draws one item, either a saved replay (name, mode, course,
   car, best time, size in sectors) or the New File, Exit or Ok entry. */
#include <stdio.h>
#include <string.h>
#include "gt_crt.h"
#include "mc_screen_enums.h"
#include "replay_file.h"
#include "scroll_menu.h"
#include "screen_rect.h"
#include "gtos_internal.h"

extern char k_gtos_jp_replay_ok_label[];
extern char k_gtos_jp_replay_time_attack_label[];
extern char k_gtos_jp_replay_accel_400m_label[];
extern char k_gtos_jp_replay_accel_1000m_label[];
extern char k_gtos_jp_replay_max_speed_label[];
extern char k_gtos_jp_replay_test_course_label[];
extern char k_gtos_jp_replay_license_label[];
extern char k_gtos_jp_replay_license_b_fmt[];
extern char k_gtos_jp_replay_license_a_fmt[];
extern char k_gtos_jp_replay_license_ia_fmt[];
extern char k_gtos_jp_mc_sector_unit_str[];
extern char *k_gtos_jp_gt_cup_name_table[];
extern char *k_gtos_replay_run_mode_table[];

char *strip_arcade_prefix(char *str);
int menu_palette_color(int index, int level);
int menu_gray_color(int gray);
int menu_pulse_channel(int channel, int scale);
void draw_time(int, int, int, unsigned char *);
void draw_spaced_text(void *ot, int x, int y, const char *text, int spacing);
int font_text_width_spaced(int font, char *str, int spacing);
void *add_tpage_prim(void *ot, unsigned short mode);
void *draw_rect_poly(void *ot, const void *rect, unsigned int color);
int car_display_name(int);
void font_set_face(int font);
void font_set_mode(int code);
void font_set_tint(unsigned int rgb);
int font_string_width(int font, char *s);
#ifndef GTOS_REPLAY_JOINED
void font_print_string(void *ot, int x, int y, const char *str);
#endif
char *format_lap_time(char *dst, unsigned int time_ms);
void *draw_rect_outline(void *ot, const void *rect, unsigned int color);

/* Draws one replay-list row with car, course, and mode labels, formatted time, block count, and 16-frame slide-out delete fade. */
void replay_item_draw(int ot, int x, int y, int alpha, int item, int selected, int mode, int show_sectors)
{
    ScreenRect rect;
    char car_name[256];
    char license_buf[256];
    char time_buf[16];
    char sector_buf[32];
    int draw_y;
    int draw_x;
    char *title;
    char *mode_str;
    char *course_str;
    int is_entry = 0;
    int sectors = 0;
    int truncated = 0;
    int kind;
    int bg_alpha;
    ReplayDir *header = (ReplayDir *)g_gtos_replay_header_ptr;

    if (*(unsigned char *)g_gtos_replay_delete_anim != 0 && (selected & 1)) {
        int steps = 16 - *(unsigned char *)g_gtos_replay_delete_anim;
        x += steps * 16;
        alpha -= (alpha * steps) / 16;
    }

    kind = g_gtos_replay_list_items[item].param;
    bg_alpha = alpha;
    if (*(signed char *)&g_gtos_replay_delete_filter != 0) {
        if (kind == REPLAY_ROW_NEW_FILE || kind == REPLAY_ROW_NEW_FILE_FULL) {
            alpha >>= 1;
            bg_alpha >>= 2;
        }
    } else if ((kind == REPLAY_ROW_NEW_FILE_FULL) | (kind == REPLAY_ROW_ENTRY_DISABLED)) {
        alpha >>= 1;
        bg_alpha >>= 2;
    }

    switch (kind) {
    case REPLAY_ROW_OK:
        title = k_gtos_jp_replay_ok_label;
        draw_x = x - (font_string_width(2, title) >> 1);
        draw_y = y + 9;
        mode_str = course_str = title;
        break;
    case REPLAY_ROW_NEW_FILE:
    case REPLAY_ROW_NEW_FILE_FULL:
        title = k_gtmain_eu_mc_new_file_label;
        draw_x = x - (font_string_width(2, title) >> 1);
        draw_y = y + 9;
        mode_str = course_str = title;
        break;
    case REPLAY_ROW_EXIT:
        title = k_gtmain_eu_mc_exit_label;
        draw_x = x - (font_string_width(2, title) >> 1);
        draw_y = y + 9;
        mode_str = course_str = title;
        break;
    case REPLAY_ROW_ENTRY_OK:
    case REPLAY_ROW_ENTRY_DISABLED:
    default:
        {
            unsigned int submode;
            int execMode, runMode;
            int number;

            title = header->entries[item].name;
            crt_strcpy(car_name, (char *)car_display_name(header->entries[item].car_id));
            number = header->entries[item].course;
            execMode = header->entries[item].exec_mode;
            runMode = header->entries[item].run_mode;
            submode = header->entries[item].mode_detail;

            switch (runMode) {
            case 4:
                {
                    char *fmt;
                    number = submode & 15;
                    switch (submode >> 4) {
                    case 0:
                        fmt = k_gtos_jp_replay_license_b_fmt;
                        break;
                    case 1:
                        fmt = k_gtos_jp_replay_license_a_fmt;
                        break;
                    default:
                        fmt = k_gtos_jp_replay_license_ia_fmt;
                        break;
                    }
                    crt_sprintf_gtos_alias(license_buf, fmt, number + 1);
                    mode_str = k_gtos_jp_replay_license_label;
                    course_str = license_buf;
                }
                break;
            case 5:
                switch (submode) {
                case 0:
                    mode_str = k_gtos_jp_replay_accel_400m_label;
                    break;
                case 1:
                    mode_str = k_gtos_jp_replay_accel_1000m_label;
                    break;
                default:
                    mode_str = k_gtos_jp_replay_max_speed_label;
                    break;
                }
                course_str = k_gtos_jp_replay_test_course_label;
                break;
            case 3:
                mode_str = k_gtos_jp_gt_cup_name_table[submode];
                course_str = (char *)get_course_name(number);
                break;
            case 1:
                if (execMode == 1) {
                    mode_str = k_gtos_jp_replay_time_attack_label;
                    course_str = (char *)get_course_name(number);
                    break;
                }
                /* fallthrough */
            default:
                mode_str = k_gtos_replay_run_mode_table[runMode];
                course_str = (char *)get_course_name(number);
                break;
            }

            sectors = header->entries[item].blocks;
            format_lap_time(time_buf, header->entries[item].time);
            draw_x = x - 136;
            draw_y = y;
            is_entry = 1;
            time_buf[5] = '\0';
        }
        break;
    }

    if (*(unsigned char *)g_gtos_replay_delete_anim == 0 && (selected & 1)) {
        int pulse = menu_pulse_channel(PULSE_CH_R, alpha);
        int color;
        {
            short x0 = x - 144;
            short y0 = y - 1;
            short x1 = x + 143;
            short y1 = y + 38;
            ScreenRect t;
            t.x0 = x0;
            t.y0 = y0;
            t.x1 = x1;
            t.y1 = y1;
            rect = t;
        }
        if (*(signed char *)&g_gtos_replay_delete_tint != 0) {
            color = ((((pulse * 63) >> 7) + 127) & 0xff) | 0x022f2f00;
        } else {
            int r = (((pulse * 63) >> 7) + 127) & 0xff;
            int gb = (((pulse * 127) >> 7) + 127) & 0xff;
            color = r | (gb << 8) | (gb << 16) | 0x02000000;
        }
        draw_rect_outline((void *)ot, &rect, color);
    }

    font_set_mode(0);
    font_set_tint(menu_gray_color(alpha));
    font_set_face(2);
    font_print_string(ot, draw_x, draw_y, title);

    if (is_entry) {
        int mode_y = draw_y + 18;
        int car_y;
        int len;

        font_set_tint(menu_palette_color(7, alpha));
        font_set_face(1);
        draw_spaced_text(ot, draw_x + 16, mode_y, (int)mode_str, 0);
        draw_spaced_text(ot, draw_x + 112, mode_y, (int)strip_arcade_prefix(course_str), 0);

        len = crt_strlen(car_name);
        while (font_text_width_spaced(1, car_name, 0) >= 140 && --len >= 0) {
            car_name[len] = '\0';
            truncated = 1;
        }
        if (truncated) {
            crt_strcat(car_name, "...");
        }

        car_y = draw_y + 28;
        draw_spaced_text(ot, draw_x + 16, car_y, (int)car_name, 0);
        font_set_tint(menu_palette_color(6, alpha));
        draw_time(ot, draw_x + 170, car_y, (unsigned char *)time_buf);

        if (show_sectors != 0) {
            crt_sprintf_gtos_alias(sector_buf, "%d", sectors);
            draw_spaced_text(ot, draw_x + 234 - font_text_width_spaced(1, sector_buf, 0), car_y, (int)sector_buf, 0);
            draw_spaced_text(ot, draw_x + 236, car_y, (int)k_gtos_jp_mc_sector_unit_str, 0);
        }
    }

    {
        short x0 = x - 144;
        short y0 = y;
        short x1 = x + 143;
        short y1 = y + 37;
        ScreenRect t;
        t.x0 = x0;
        t.y0 = y0;
        t.x1 = x1;
        t.y1 = y1;
        rect = t;
    }
    switch (mode) {
    case MC_REPLAY_OP_LOAD:
    case MC_REPLAY_OP_LOAD_GHOST:
        draw_rect_poly(
            (unsigned int *)ot,
            (unsigned int *)&rect,
            ((((bg_alpha * 63) >> 7) & 0xff) << 8) | ((((bg_alpha * 79) >> 7) & 0xff) << 16) | 0x02000000);
        break;
    default:
        draw_rect_poly(
            (unsigned int *)ot,
            (unsigned int *)&rect,
            (((bg_alpha * 63) >> 7) & 0xff) | ((((bg_alpha * 31) >> 7) & 0xff) << 8) | 0x02000000);
        break;
    }
    add_tpage_prim((unsigned int *)ot, 0x220);
}

#endif
