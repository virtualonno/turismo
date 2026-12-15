#include "gt_crt.h"
#include "keyboard_input.h"
#include "gtmain_internal.h"

/* Text replacement in the on-screen keyboard. */

int keyboard_set_text(KbState *kb, const char *str)
{
    int len;

    crt_strcpy(kb->str, str);
    len = crt_strlen(str);
    kb->len = len;
    kb->pos = len;
    return len;
}

/* Key grid and text editing for the on-screen keyboard. */

int keyboard_grid_char(signed char col, signed char row)
{
    int r;
    if (row < KEYBOARD_DONE_ROW) {
        int s = row << 4;
        int t;
        t = col + 32;
        r = s + t;
    } else {
        r = -1;
    }
    return r;
}

extern char g_gtmain_kb_measure_char_buf[4];

int keyboard_input(KbState *kb, unsigned short *pad)
{
    int ret;
    int i;
    int buttons;
    int len;
    int pos;
    char *str;

    ret = -1;
    i = 16;
    buttons = pad[2] | pad[4];
    if (kb->width != 0) {
        kb->pos = menu_step_cursor(buttons, kb->pos, kb->len + 1, 0x400, 0x800, MENU_SFX_CURSOR, 0);
    }
    switch (kb->row) {
    case KEYBOARD_DONE_ROW:
        break;
    case KEYBOARD_LAST_CHAR_ROW:
        i = 15;
        /* fallthrough */
    default:
        kb->col = menu_step_cursor(buttons, kb->col, i, 0x80, 0x20, MENU_SFX_CURSOR, 1);
        break;
    }
    kb->row = menu_step_cursor(buttons, kb->row, KEYBOARD_ROW_COUNT, 0x10, 0x40, MENU_SFX_CURSOR, 1);
    if (kb->col == 15 && kb->row == KEYBOARD_LAST_CHAR_ROW) {
        kb->col = 14;
    }
    buttons = pad[2];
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
                    menu_play_sfx(MENU_SFX_ERROR);
                    return ret;
                }
                g_gtmain_kb_measure_char_buf[0] = ch;
                i = font_string_width(KEYBOARD_TEXT_FONT, str) + font_string_width(KEYBOARD_TEXT_FONT, g_gtmain_kb_measure_char_buf);
                if (kb->width != 0 && i >= kb->width) {
                    menu_play_sfx(MENU_SFX_ERROR);
                    return ret;
                }
                for (i = len + 1; i > pos; i--) {
                    str[i] = str[i - 1];
                }
                str[pos] = ch;
                kb->pos++;
                kb->len++;
                menu_play_sfx(MENU_SFX_CONFIRM);
                if (kb->width == 0 && kb->len >= kb->max_len) {
                    kb->col = 7;
                    kb->row = KEYBOARD_DONE_ROW;
                }
            }
        }
        if ((buttons & 0x1000) && kb->width != 0) {
            ret = -2;
        }
        if ((pad[2] | pad[4]) & 0x8000) {
            if (pos == 0) {
                menu_play_sfx(MENU_SFX_ERROR);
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
                menu_play_sfx(MENU_SFX_CANCEL);
            }
        }
    }
    return ret;
}
