#include "gt_crt.h"
#include "keyboard.h"
#include "keyboard_state.h"
#include "screen_rect.h"
#include "gtos_internal.h"

/* Text replacement in the on-screen keyboard. */

int kb_set_text(KbState *kb, const char *str)
{
    int len;

    crt_strcpy(kb->str, str);
    len = crt_strlen(str);
    kb->len = len;
    kb->pos = len;
    return len;
}

int keyboard_grid_char(signed char col, signed char row)
{
    int r;
    if (row < 6) {
        int s = row << 4;
        int t;
        t = col + 32;
        r = s + t;
    } else {
        r = -1;
    }
    return r;
}

char g_gtmain_kb_measure_char_buf[4] = " ";
void menu_play_sfx(int index);
int font_string_width(int font, char *s);

enum {
    KB_ROW_ACTIONS = 6
};

int keyboard_input_update(KbState *kb, int pad_arg)
{
    int ret;
    int i;
    int buttons;
    int len;
    int pos;
    char *str;

    ret = -1;
    i = 16;
    buttons = ((unsigned short *)pad_arg)[2] | ((unsigned short *)pad_arg)[4];
    if (kb->width != 0) {
        kb->pos = menu_step_value(buttons, kb->pos, kb->len + 1, 0x400, 0x800, 0, 0);
    }
    switch (kb->row) {
    case KEYBOARD_DONE_ROW:
        break;
    case KEYBOARD_LAST_CHAR_ROW:
        i = 15;
    default:
        kb->col = menu_step_value(buttons, kb->col, i, 0x80, 0x20, 0, 1);
        break;
    }
    kb->row = menu_step_value(buttons, kb->row, KEYBOARD_ROW_COUNT, 0x10, 0x40, 0, 1);
    if (kb->col == 15 && kb->row == KEYBOARD_LAST_CHAR_ROW) {
        kb->col = 14;
    }
    buttons = ((unsigned short *)pad_arg)[2];
    len = kb->len;
    pos = kb->pos;
    str = kb->str;
    if (buttons & 8) {
        ret = 0;
    } else {
        if (buttons & 0x6000) {
            int ch = keyboard_grid_char(kb->col, kb->row);
            if (ch < 0) {
                ret = 0;
            } else {
                if (len >= kb->max_len) {
                    menu_play_sfx(6);
                    return ret;
                }
                g_gtmain_kb_measure_char_buf[0] = ch;
                i = font_string_width(2, str) + font_string_width(2, g_gtmain_kb_measure_char_buf);
                if (kb->width != 0 && i >= kb->width) {
                    menu_play_sfx(6);
                    return ret;
                }
                for (i = len + 1; i > pos; i--) {
                    str[i] = str[i - 1];
                }
                str[pos] = ch;
                kb->pos++;
                kb->len++;
                menu_play_sfx(5);
                if (kb->width == 0 && kb->len >= kb->max_len) {
                    kb->col = 7;
                    kb->row = KB_ROW_ACTIONS;
                }
            }
        }
        if ((buttons & 0x1000) && kb->width != 0) {
            ret = -2;
        }
        if ((((unsigned short *)pad_arg)[2] | ((unsigned short *)pad_arg)[4]) & 0x8000) {
            if (pos == 0) {
                menu_play_sfx(6);
            } else {
                i = pos;
                if (pos <= len) {
                    char *p = (char *)(i + (int)str);
                    do {
                        p[-1] = p[0];
                        i++;
                        p++;
                    } while (i <= len);
                }
                kb->pos--;
                kb->len--;
                menu_play_sfx(3);
            }
        }
    }
    return ret;
}
#if defined(VERSION_US) || defined(VERSION_EU)

#endif

int menu_pulse_channel(int, int); int font_string_width(int, char *);
void draw_arrow_up(int, int, int, int); void draw_arrow_down(int, int, int, int);
int menu_gray_color(int); void *draw_rect_outline(void *ot, const void *rect, unsigned int color);
void font_set_face(int); extern int font_print_string(int, int, int, int);

void keyboard_draw_field_var(int ot, KbState *edit, int x, int y, int shade) {
    int col; char *str; char *cp; unsigned char saved; int cx; PackedScreenRect r, r2;
    x -= edit->width >> 1;
    col = menu_pulse_channel(PULSE_CH_B, shade) & 0xff;
    str = edit->str; cp = str + edit->pos; saved = *cp; *cp = 0;
    cx = x + font_string_width(2, str); *cp = saved;
    draw_arrow_up(ot, cx, y + 27, col);
    draw_arrow_down(ot, cx, y + 8, col);
    r2.s.x0 = x; r2.s.y0 = y + 26; r2.s.x1 = edit->width + x - 1; r2.s.y1 = y + 26;
    r = r2;
    draw_rect_outline((void *)ot, r.w, menu_gray_color(shade >> 2));
    font_set_face(2);
    font_print_string(ot, x, y + 8, (int)edit->str);
}

void keyboard_draw_field_fixed(int ot, KbState *edit, int cx, int y0, int fade)
{
    int x;
    int i;
    int n;
    int more;
    short y;
    PackedScreenRect r;
    char buf[2];
    PackedScreenRect r2;

    more = 1;
    buf[0] = 0;
    buf[1] = 0;
    n = edit->max_len;
    font_set_face(3);
    x = cx - (n * 12 + (n - 1) * 4);
    for (i = 0; i < n; i++) {
        y = y0 + 26;
        r2.s.x0 = x; r2.s.y0 = y; r2.s.x1 = x + 23; r2.s.y1 = y;
        r = r2;
        if (i == edit->pos) {
            draw_rect_outline((void *)ot, r.w, menu_pulse_channel(PULSE_CH_B, fade) & 0xff);
        } else {
            draw_rect_outline((void *)ot, r.w, menu_gray_color(fade >> 2));
        }
        if (more) {
            buf[0] = edit->str[i];
            if (buf[0] == 0) {
                more = 0;
            } else {
                font_print_string(ot, x + ((24 - font_string_width(3, buf)) >> 1), y0, (int)buf);
            }
        }
        x += 32;
    }
}
