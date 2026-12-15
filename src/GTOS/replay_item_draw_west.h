/* Shared Western (US/EU) replay list item drawer included by
 * replay_item_draw_us.c and replay_item_draw_eu.c with regional symbol macros. */
#include <stdio.h>
#include <string.h>
#include "gt_crt.h"
#include "replay_file.h"
#include "scroll_menu.h"
#include "screen_rect.h"
#include "menu_pulse.h"

char *strip_arcade_prefix(char *);
int menu_palette_color(int index, int level);
int menu_gray_color(int gray);
int menu_pulse_channel(int channel, int scale);
void draw_time(int, int, int, unsigned char *);
void draw_spaced_text(void *ot, int x, int y, const char *text, int spacing);
int font_text_width_spaced(int font, char *str, int spacing);
void string_truncate_ellipsis(char *, int);
void *add_tpage_prim(void *, unsigned short);
void *draw_rect_poly(void *, const void *, unsigned int);
int machine_name(int);
void font_set_face(int font);
void font_set_mode(int code);
void font_set_tint(unsigned int rgb);
int font_string_width(int font, char *s);
void font_print_string(void *ot, int x, int y, const char *str);
char *format_lap_time(char *, unsigned int);
void *draw_rect_outline(void *ot, const void *rect, unsigned int color);
int RID_COURSE_DISPLAY_NAME(int);

/* Renders one replay list row with car, course, mode badge, formatted time, block count, and 16-frame slide-out delete animation. */
void RID_FUNC(int ot, int x, int y, int alpha, int item, int selected, int mode, int show_sectors)
{
    ScreenRect rect;
    char car_name[256];
    char license_buf[256];
    char text_buf[256];
    char time_buf[16];
    char sector_buf[32];
    int draw_y;
    int draw_x;
    char *title;
    char *mode_str;
    char *course_str;
    int is_entry = 0;
    int sectors = 0;
    int kind;
    int bg_alpha;
    ReplayDir *header = (ReplayDir *)RID_HEADER_PTR;

    if (RID_DELETE_ANIM != 0 && (selected & 1)) {
        int d = 16 - RID_DELETE_ANIM;
        x += d * 16;
        alpha -= (alpha * d) / 16;
    }

    kind = ((struct ScrollMenuItem *)RID_ENTRIES)[item].param;
    bg_alpha = alpha;
    if (*(signed char *)&RID_DIM_INELIGIBLE != 0) {
        if (kind == 2 || kind == 3) {
            alpha >>= 1;
            bg_alpha >>= 2;
        }
    } else if ((kind == 3) | (kind == 1)) {
        alpha >>= 1;
        bg_alpha >>= 2;
    }

    switch (kind) {
    case 5:
        title = RID_OK_ENTRY_LABEL;
        draw_x = x - (font_string_width(2, title) >> 1);
        draw_y = y + 9;
        mode_str = course_str = title;
        break;
    case 2:
    case 3:
        title = RID_NEW_FILE_LABEL;
        draw_x = x - (font_string_width(2, title) >> 1);
        draw_y = y + 9;
        mode_str = course_str = title;
        break;
    case 4:
        title = RID_EXIT_ENTRY_LABEL;
        draw_x = x - (font_string_width(2, title) >> 1);
        draw_y = y + 9;
        mode_str = course_str = title;
        break;
    case 0:
    case 1:
    default:
        {
            unsigned int submode;
            int execMode, runMode;
            int number;

            title = header->entries[item].name;
            crt_strcpy(car_name, (char *)machine_name(header->entries[item].car_id));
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
                        fmt = RID_LICENSE_B_FMT;
                        break;
                    case 1:
                        fmt = RID_LICENSE_A_FMT;
                        break;
                    default:
                        fmt = RID_LICENSE_IA_FMT;
                        break;
                    }
                    crt_sprintf_gtos_alias(license_buf, fmt, number + 1);
                    mode_str = RID_LICENSE_LABEL;
                    course_str = license_buf;
                }
                break;
            case 5:
                switch (submode) {
                case 0:
                    mode_str = RID_ACCEL_400M_LABEL;
                    break;
                case 1:
                    mode_str = RID_ACCEL_1000M_LABEL;
                    break;
                default:
                    mode_str = RID_MAX_SPEED_LABEL;
                    break;
                }
                course_str = RID_TEST_COURSE_LABEL;
                break;
            case 3:
                mode_str = RID_CUP_EVENT_NAMES[submode];
                course_str = (char *)RID_COURSE_DISPLAY_NAME(number);
                break;
            case 1:
                if (execMode == 1) {
                    mode_str = RID_TIME_TRIAL_LABEL;
                    course_str = (char *)RID_COURSE_DISPLAY_NAME(number);
                    break;
                }
                /* fallthrough */
            default:
                mode_str = RID_EVENT_MODE_STRS[runMode];
                course_str = (char *)RID_COURSE_DISPLAY_NAME(number);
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

    if (RID_DELETE_ANIM == 0 && (selected & 1)) {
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
        if (*(signed char *)&RID_DELETE_TINT != 0) {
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
    font_print_string(ot, draw_x, draw_y, (int)title);

    if (is_entry) {
        int y2;

        font_set_tint(menu_palette_color(7, alpha));
        font_set_face(1);
        crt_strcpy(text_buf, mode_str);
        string_truncate_ellipsis(text_buf, 112);
        draw_spaced_text(ot, draw_x + 16, draw_y + 18, (int)text_buf, 0);
        crt_strcpy(text_buf, strip_arcade_prefix(course_str));
        string_truncate_ellipsis(text_buf, 120);
        draw_spaced_text(ot, draw_x + 144, draw_y + 18, (int)text_buf, 0);
        string_truncate_ellipsis(car_name, 140);
        y2 = draw_y + 28;
        draw_spaced_text(ot, draw_x + 16, y2, (int)car_name, 0);
        font_set_tint(menu_palette_color(6, alpha));
        draw_time(ot, draw_x + 170, y2, (unsigned char *)time_buf);

        if (show_sectors != 0) {
            crt_sprintf_gtos_alias(sector_buf, "%d", sectors);
            draw_spaced_text(ot, draw_x + 234 - font_text_width_spaced(1, sector_buf, 0), y2, (int)sector_buf, 0);
            draw_spaced_text(ot, draw_x + 236, y2, (int)RID_SECTOR_UNIT_STR, 0);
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
    case 3:
    case 4:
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
