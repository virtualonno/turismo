/* Received wire-layout button masks in PadState.held / PadState.trig. */
#include "font/font_glyph.h"
#include "audio/menu_sfx.h"
#include "ui/ui_decls.h"
#include "../pad_bind_actions.h"
#include "../pad_config.h"
#include "input/player_pad.h"
#include "input/pad_mgr.h"
#include "../gtos_internal.h"
#include "graphics/texture_sprite.h"
#include "screens/screens_decls.h"
#include "graphics/screen_rect.h"
#include "../gtos_data_externs.h"

static unsigned char *s_pad_cfg_raw_bufs[2];
static unsigned char s_pad_cfg_dev_kind[2];
static signed char s_pad_cfg_edit_focus;
static unsigned char s_negcon_calib_lo;
static unsigned char s_negcon_calib_hi;

asm("\t.globl\tg_gtos_pad_cfg_raw_bufs\n"
    "g_gtos_pad_cfg_raw_bufs = s_pad_cfg_raw_bufs\n"
    "\t.globl\tg_gtos_pad_cfg_dev_kind\n"
    "g_gtos_pad_cfg_dev_kind = s_pad_cfg_dev_kind\n"
    "\t.globl\tg_gtos_pad_cfg_edit_focus\n"
    "g_gtos_pad_cfg_edit_focus = s_pad_cfg_edit_focus\n"
    "\t.globl\tg_gtos_negcon_calib_lo\n"
    "g_gtos_negcon_calib_lo = s_negcon_calib_lo\n"
    "\t.globl\tg_gtos_negcon_calib_hi\n"
    "g_gtos_negcon_calib_hi = s_negcon_calib_hi\n");

#define PAD_WIRE_START    0x0008
#define PAD_WIRE_UP       0x0010
#define PAD_WIRE_RIGHT    0x0020
#define PAD_WIRE_DOWN     0x0040
#define PAD_WIRE_LEFT     0x0080
#define PAD_WIRE_L2       0x0100
#define PAD_WIRE_R2       0x0200
#define PAD_WIRE_L1       0x0400
#define PAD_WIRE_R1       0x0800
#define PAD_WIRE_TRIANGLE 0x1000
#define PAD_WIRE_CIRCLE   0x2000
#define PAD_WIRE_CROSS    0x4000
#define PAD_WIRE_SQUARE   0x8000

/* Non-binding axis-cycle commands returned on Left/Right without Start held. */
#define PAD_CFG_CMD_PREV -1
#define PAD_CFG_CMD_NEXT -2

static int pad_config_read_key(PadState *pad)
{
    unsigned short held = pad->held;
    unsigned short pressed = pad->trig;
    int r = 0;
    if (held & PAD_WIRE_START) {
        if (pressed & PAD_WIRE_UP) {
            r = 4;
        }
        if (pressed & PAD_WIRE_DOWN) {
            r = 6;
        }
        if (pressed & PAD_WIRE_LEFT) {
            r = 7;
        }
        if (pressed & PAD_WIRE_RIGHT) {
            r = 5;
        }
    } else {
        if (pressed & PAD_WIRE_LEFT) {
            r = PAD_CFG_CMD_PREV;
        }
        if (pressed & PAD_WIRE_RIGHT) {
            r = PAD_CFG_CMD_NEXT;
        }
        if (pressed & PAD_WIRE_TRIANGLE) {
            r = 12;
        }
        if (pressed & PAD_WIRE_SQUARE) {
            r = 15;
        }
        if (pressed & PAD_WIRE_CROSS) {
            r = 14;
        }
        if (pressed & PAD_WIRE_CIRCLE) {
            r = 13;
        }
        if (pressed & PAD_WIRE_L1) {
            r = 10;
        }
        if (pressed & PAD_WIRE_L2) {
            r = 8;
        }
        if (pressed & PAD_WIRE_R1) {
            r = 11;
        }
        if (pressed & PAD_WIRE_R2) {
            r = 9;
        }
    }
    return r;
}


void pad_config_apply_input(int action, PadState *pad, int port, PlayerPadBindings *maps)
{
    int kind = s_pad_cfg_dev_kind[port];
    int key;

    if (action == 0) {
        return;
    }
    key = pad_config_read_key(pad);
    if (action == 1) {
        if (key == 13 || key == 14) {
            pad_reset_default_bindings((struct PadConfig *)maps, kind);
            menu_play_sfx(MENU_SFX_CONFIRM);
        }
        return;
    }
    switch (kind) {
    case PAD_DEV_DIGITAL:
        if (key > 0) {
            if (pad_bind_digital_action(action, key, (PadActionMap *)&maps->digital) != 0) {
                menu_play_sfx(MENU_SFX_CONFIRM);
            } else {
                menu_play_sfx(MENU_SFX_ERROR);
            }
        }
        break;
    case PAD_DEV_ANALOG:
        if (key != 0) {
            if (key < 0) {
                if (pad_cycle_analog_axis(action, key, (AnalogBindings *)&maps->analog) != 0) {
                    menu_play_sfx(MENU_SFX_CONFIRM);
                }
            } else {
                if (pad_bind_analog_action(action, key, (AnalogBindings *)&maps->analog) != 0) {
                    menu_play_sfx(MENU_SFX_CONFIRM);
                } else {
                    menu_play_sfx(MENU_SFX_ERROR);
                }
            }
        }
        break;
    case PAD_DEV_NEGCON:
        if (key != 0) {
            if (key < 0) {
                if (pad_toggle_negcon_steer(action, key, (PadActionMap *)&maps->negcon) != 0) {
                    menu_play_sfx(MENU_SFX_CONFIRM);
                }
            } else {
                if (pad_bind_negcon_action(action, key, (PadActionMap *)&maps->negcon) != 0) {
                    menu_play_sfx(MENU_SFX_CONFIRM);
                } else {
                    menu_play_sfx(MENU_SFX_ERROR);
                }
            }
        }
        break;
    }
}

void pad_detect_kind(unsigned char *raw_buf, int port)
{
    s_pad_cfg_raw_bufs[port] = raw_buf;
    if (raw_buf[0] != 0) {
        s_pad_cfg_dev_kind[port] = PAD_DEV_NONE;
        return;
    }
    switch (raw_buf[1] & 0xf0) {
    case PAD_TYPE_NEGCON:
        s_pad_cfg_dev_kind[port] = PAD_DEV_NEGCON;
        break;
    case PAD_TYPE_DIGITAL:
        s_pad_cfg_dev_kind[port] = PAD_DEV_DIGITAL;
        break;
    case PAD_TYPE_ANALOG_JOY:
        s_pad_cfg_dev_kind[port] = PAD_DEV_ANALOG;
        break;
    case PAD_TYPE_ANALOG_PAD:
        s_pad_cfg_dev_kind[port] = PAD_DEV_ANALOG;
        break;
    default:
        s_pad_cfg_dev_kind[port] = PAD_DEV_NONE;
        break;
    }
}



static inline int offset_left(int x, int dx)
{
    return x - dx;
}

/* Draws the active steering input badge (D-pad, left/right DualShock stick, or neGcon twist) with callout lines to the controller diagram. */
static void pad_draw_steer_binding(int binding, int list, int x, int y, int top, int alpha, int mode, int shade, int right)
{
    ScreenRect line;

    switch (mode) {
    case PAD_DEV_DIGITAL:
    draw_digital:
        if (binding == PAD_CODE_DPAD_STEER) {
            int w;
            int half_alpha;

            font_set_face(FONT_FACE_12);
            half_alpha = alpha >> 1;
            font_set_tint(menu_gray_color(half_alpha));
            w = font_text_width_spaced(2, k_gtos_jp_ctrl_digital_label, 0);
            font_print_string(list, offset_left(x, (w >> 1) - 12), top, k_gtos_jp_ctrl_digital_label);
            draw_sprite(&k_gtos_ctrl_button_sprites[23], list, offset_left(x, (w >> 1) + 4), top, half_alpha);
        }
        break;
    case PAD_DEV_ANALOG:
        {
            short x0;
            short x1;

            switch (binding) {
            case PAD_CODE_DPAD_STEER:
                goto draw_digital_arrows;
            case PAD_CODE_STICK_R_X:
                if ((blink_on != 0) & (s_pad_cfg_edit_focus != 0)) {
                    draw_arrow_left(list, x - 16, top + 7, menu_palette_color(0, 255));
                    draw_arrow_right(list, x + 32, top + 7, menu_palette_color(0, 255));
                }
                draw_sprite(&k_gtos_ctrl_button_sprites[11], list, x - 8, top, alpha >> 1);
                if (right != 0) {
                    short y0, end_x, end_y;
                    draw_sprite(&k_gtos_ctrl_button_sprites[32], list, x + 27, y + 182, menu_pulse_channel(PULSE_CH_R, alpha >> 2));
                    x0 = x + 32;
                    y0 = top + 7;
                    x1 = x + 56;
                    { ScreenRect pts = { x0, y0, x1, y0 }; line = pts; }
                    add_line_f2(list, &line, menu_palette_color(6, shade));
                    end_x = x + 31;
                    end_y = y + 186;
                    { ScreenRect pts = { x1, y0, end_x, end_y }; line = pts; }
                    add_line_f2(list, &line, menu_palette_color(6, shade));
                } else {
                    short y0, end_x, end_y;
                    draw_sprite(&k_gtos_ctrl_button_sprites[32], list, x - 33, y + 182, menu_pulse_channel(PULSE_CH_R, alpha >> 2));
                    x0 = x - 16;
                    y0 = top + 7;
                    x1 = x - 40;
                    { ScreenRect pts = { x0, y0, x1, y0 }; line = pts; }
                    add_line_f2(list, &line, menu_palette_color(6, shade));
                    end_x = x - 29;
                    end_y = y + 186;
                    { ScreenRect pts = { x1, y0, end_x, end_y }; line = pts; }
                    add_line_f2(list, &line, menu_palette_color(6, shade));
                }
                break;
            case PAD_CODE_STICK_L_X:
                if ((blink_on != 0) & (s_pad_cfg_edit_focus != 0)) {
                    draw_arrow_left(list, x - 16, top + 7, menu_palette_color(0, 255));
                    draw_arrow_right(list, x + 32, top + 7, menu_palette_color(0, 255));
                }
                draw_sprite(&k_gtos_ctrl_button_sprites[17], list, x - 8, top, alpha >> 1);
                if (right != 0) {
                    short y0, end_x, end_y;
                    draw_sprite(&k_gtos_ctrl_button_sprites[32], list, x + 44, y + 182, menu_pulse_channel(PULSE_CH_R, alpha >> 2));
                    x0 = x + 32;
                    y0 = top + 7;
                    x1 = x + 56;
                    { ScreenRect pts = { x0, y0, x1, y0 }; line = pts; }
                    add_line_f2(list, &line, menu_palette_color(6, shade));
                    end_x = x + 48;
                    end_y = y + 186;
                    { ScreenRect pts = { x1, y0, end_x, end_y }; line = pts; }
                    add_line_f2(list, &line, menu_palette_color(6, shade));
                } else {
                    short y0, end_x, end_y;
                    draw_sprite(&k_gtos_ctrl_button_sprites[32], list, x - 16, y + 182, menu_pulse_channel(PULSE_CH_R, alpha >> 2));
                    x0 = x - 16;
                    y0 = top + 7;
                    x1 = x - 40;
                    { ScreenRect pts = { x0, y0, x1, y0 }; line = pts; }
                    add_line_f2(list, &line, menu_palette_color(6, shade));
                    end_x = x - 12;
                    end_y = y + 186;
                    { ScreenRect pts = { x1, y0, end_x, end_y }; line = pts; }
                    add_line_f2(list, &line, menu_palette_color(6, shade));
                }
                break;
            }
        }
        break;
    case PAD_DEV_NEGCON:
    {
        int arrow_pos;

        switch (binding) {
        case PAD_CODE_DPAD_STEER:
        draw_digital_arrows:
            if ((blink_on != 0) & (s_pad_cfg_edit_focus != 0)) {
                int col;
                int dx;

                arrow_pos = font_text_width_spaced(2, k_gtos_jp_ctrl_digital_label, 0);
                col = menu_palette_color(0, 255);
                dx = (arrow_pos >> 1) + 12;
                draw_arrow_left(list, x - dx, top + 7, col);
                draw_arrow_right(list, x + dx + 16, top + 7, menu_palette_color(0, 255));
            }
            goto draw_digital;
        case PAD_CODE_STICK_L_X:
            if ((blink_on != 0) & (s_pad_cfg_edit_focus != 0)) {
                draw_arrow_left(list, x - 16, top + 7, menu_palette_color(0, 255));
                arrow_pos = top + 7;
                draw_arrow_right(list, x + 32, arrow_pos, menu_palette_color(0, 255));
            }
            draw_sprite(&k_gtos_ctrl_button_sprites[24], list, x - 8, top, alpha >> 1);
            break;
        }
        break;
    }
    }
}

static void pad_draw_analog_callout(int kind, int list, int x, int y, int top, int shade, int enabled, int right)
{
    ScreenRect line;
    short coord0, coord1;
    int end;
    y += 186;
    if (enabled != 1)
        return;
    switch (kind) {
    case PAD_CODE_STICK_L_X:
    case PAD_CODE_STICK_L_Y:
        if (right) {
            coord1 = x + 40;
            end = x + 48;
            coord0 = top + 16;
        } else {
            coord1 = x - 24;
            end = x - 12;
            coord0 = top + 16;
        }
        {
            ScreenRect points = { coord1, coord0, end, y };
            line = points;
        }
        draw_sprite(&k_gtos_ctrl_button_sprites[32], list, end - 4, y - 4, menu_pulse_channel(PULSE_CH_R, shade >> 1));
        add_line_f2(list, &line, menu_palette_color(6, shade));
        break;
    case PAD_CODE_STICK_R_X:
    case PAD_CODE_STICK_R_Y:
        if (right) {
            coord1 = x + 40;
            end = x + 31;
            coord0 = top + 16;
        } else {
            coord1 = x - 24;
            end = x - 29;
            coord0 = top + 16;
        }
        {
            ScreenRect points = { coord1, coord0, end, y };
            line = points;
        }
        draw_sprite(&k_gtos_ctrl_button_sprites[32], list, end - 4, y - 4, menu_pulse_channel(PULSE_CH_R, shade >> 1));
        add_line_f2(list, &line, menu_palette_color(6, shade));
        break;
    default:
        return;
    }
    {
        short height;
        if (right) {
            coord0 = x + 32;
            height = top + 16;
            coord1 = x + 40;
        } else {
            coord0 = x - 16;
            height = top + 16;
            coord1 = x - 24;
        }
        {
            ScreenRect points = { coord0, height, coord1, height };
            line = points;
        }
    }
    add_line_f2(list, &line, menu_palette_color(6, shade));
}

/* Draws one player's controller button-binding column in the options screen. */

static void pad_draw_button_icon(int code, int ot, int x, int y, int alpha, int kind, int stick_preset, int is_brake)
{
    int col = 3;
    char *label;

    if (kind != PAD_DEV_NEGCON) {
        switch (code) {
        case 14: code = 0; break;
        case 15: code = 1; break;
        case 12: code = 2; break;
        case 13: code = 3; break;
        case 4:  code = 18; break;
        case 6:  code = 19; break;
        case 7:  code = 20; break;
        case 5:  code = 21; break;
        case 11: x -= 8; code = 30; break;
        case 9:  x -= 8; code = 31; break;
        case 10: x -= 8; code = 28; break;
        case 8:  x -= 8; code = 29; break;
        case 17:
            if (stick_preset >= 5) { x -= 8; code = 13 - is_brake; }
            else                   { x -= 8; code = is_brake + 12; }
            break;
        case 16:
            if (stick_preset >= 5) { x -= 8; code = 15 - is_brake; }
            else                   { x -= 8; code = is_brake + 14; }
            break;
        case 19:
            if (stick_preset >= 5) { x -= 8; code = 7 - is_brake; }
            else                   { x -= 8; code = is_brake + 6; }
            break;
        case 18:
            if (stick_preset >= 5) { x -= 8; code = 9 - is_brake; }
            else                   { x -= 8; code = is_brake + 8; }
            break;
        default:
            return;
        }
        {
            TextureSprite *sprites = k_gtos_ctrl_button_sprites;
            draw_sprite(&sprites[code], ot, x, y, alpha >> 1);
        }
    } else {
        x += 4;
        switch (code) {
        case 14:
        case 17:
            code = 4;
            goto draw_spr;
        case 15:
        case 18:
            code = 5;
            goto draw_spr;
        case 4:
            code = 18;
            goto draw_spr;
        case 6:
            code = 19;
            goto draw_spr;
        case 7:
            code = 20;
            goto draw_spr;
        case 5:
            code = 21;
        draw_spr:
            {
                TextureSprite *sprites = k_gtos_ctrl_button_sprites;
                draw_sprite(&sprites[code], ot, x - 4, y, alpha >> 1);
            }
            return;
        case 13:
            label = "A";
            col = 5;
            break;
        case 12:
            label = "B";
            col = 5;
            break;
        case 10:
        case 19:
            label = "L";
            break;
        case 11:
            label = "R";
            break;
        case 8:
            label = "L2";
            break;
        case 9:
            label = "R2";
            break;
        default:
            return;
        }
        font_set_face(FONT_FACE_12);
        font_set_tint(menu_palette_color(col, alpha >> 1));
        font_print_string(ot, x, y, label);
    }
}


void pad_config_draw_column(int ot, int col_x, int screen_y, int brightness, short *row_y, PadProfile *profile, int slot, int selected_row, int unused_edge_x, int edit_focus)
{
    int alphas[11];
    unsigned char stick_preset = 0;
    int kind = s_pad_cfg_dev_kind[slot];
    int i;
    PadActionMap *cfg;
    int label_x;

    s_pad_cfg_edit_focus = edit_focus;
    for (i = 0; i < 11; i++) {
        alphas[i] = brightness;
        if ((i == selected_row) & (s_pad_cfg_edit_focus != 0)) {
            alphas[i] = menu_pulse_channel(PULSE_CH_R, brightness);
        }
    }
    if (kind == PAD_DEV_DIGITAL) {
        alphas[2] >>= 1;
    }
    switch (kind) {
    case PAD_DEV_DIGITAL:
        cfg = &profile->digital;
        break;
    case PAD_DEV_NEGCON:
        cfg = &profile->negcon;
        break;
    case PAD_DEV_ANALOG:
        cfg = (PadActionMap *)profile->analog.btn;
        stick_preset = profile->analog.stick_preset;
        if ((blink_on != 0) & (s_pad_cfg_edit_focus != 0)) {
            int arrow_y = row_y[52] + 16;
            draw_arrow_left(ot, col_x - 16, arrow_y, menu_palette_color(0, brightness));
            draw_arrow_right(ot, col_x + 32, arrow_y, menu_palette_color(0, brightness));
        }
        break;
    default:
        goto draw_label;
    }
    if (s_pad_cfg_edit_focus != 0) {
        int w0, w1;
        font_set_face(FONT_FACE_8);
        font_set_tint(menu_gray_color(alphas[0] >> 1));
        w0 = font_text_width_spaced(1, k_gtos_str_exit_jp, 0);
        font_print_string(ot, col_x - (w0 = (w0 >> 1) - 4), row_y[51] - 20, k_gtos_str_exit_jp);
        font_set_tint(menu_gray_color(alphas[1] >> 1));
        w1 = font_text_width_spaced(1, k_gtos_jp_opt_default_label, 0);
        font_print_string(ot, col_x - (w1 = (w1 >> 1) - 4), row_y[51] - 12, k_gtos_jp_opt_default_label);
    }
    pad_draw_steer_binding(cfg->button[PAD_ACTION_STEER], ot, col_x, screen_y, row_y[51], alphas[2], kind, brightness >> 1, slot);
    pad_draw_button_icon(cfg->button[PAD_ACTION_ACCEL], ot, col_x, row_y[52], alphas[3], kind, stick_preset, 0);
    pad_draw_button_icon(cfg->button[PAD_ACTION_BRAKE], ot, col_x, row_y[53], alphas[4], kind, stick_preset, 1);
    pad_draw_button_icon(cfg->button[PAD_ACTION_REVERSE], ot, col_x, row_y[54], alphas[5], kind, stick_preset, 0);
    pad_draw_button_icon(cfg->button[PAD_ACTION_SIDE_BRAKE], ot, col_x, row_y[55], alphas[6], kind, stick_preset, 0);
    pad_draw_button_icon(cfg->button[PAD_ACTION_SHIFT_UP], ot, col_x, row_y[56], alphas[7], kind, stick_preset, 0);
    pad_draw_button_icon(cfg->button[PAD_ACTION_SHIFT_DOWN], ot, col_x, row_y[57], alphas[8], kind, stick_preset, 0);
    pad_draw_button_icon(cfg->button[PAD_ACTION_REAR_VIEW], ot, col_x, row_y[58], alphas[9], kind, stick_preset, 0);
    pad_draw_button_icon(cfg->button[PAD_ACTION_VIEW_CHANGE], ot, col_x, row_y[59], alphas[10], kind, stick_preset, 0);
    pad_draw_analog_callout(cfg->button[PAD_ACTION_ACCEL], ot, col_x, screen_y, row_y[52], brightness >> 1, kind, slot);
draw_label:
    label_x = (slot != 0) ? (col_x + 8) : (col_x - 52);
    if (kind < 3) {
        draw_sprite(&k_gtos_ctrl_button_sprites[25 + kind], ot, label_x, screen_y + 162, brightness >> 2);
    }
}
