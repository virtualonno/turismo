#include "audio/menu_sfx.h"
#include "../gtos_internal.h"
#include "input/pad_mgr.h"
#include "input/player_pad.h"

enum {
    NEGCON_CALIB_ENTER_STEER_MIN = 0,
    NEGCON_CALIB_ENTER_STEER_MAX = 1,
    NEGCON_CALIB_ENTER_ADJUST = 2
};

enum {
    NEGCON_CALIB_ROW_WRAP_TOP = -1,
    NEGCON_CALIB_ROW_STEER_CENTER = 0,
    NEGCON_CALIB_ROW_STEER_LOCK = 1,
    NEGCON_CALIB_ROW_STEER_MARGIN = 2,
    NEGCON_CALIB_ROW_ACCEL_LOCK = 3,
    NEGCON_CALIB_ROW_ACCEL_MARGIN = 4,
    NEGCON_CALIB_ROW_BRAKE_LOCK = 5,
    NEGCON_CALIB_ROW_BRAKE_MARGIN = 6,
    NEGCON_CALIB_ROW_EXIT = 7,
    NEGCON_CALIB_ROW_WRAP_BOTTOM = 8
};

int negcon_calib_enter(int port, PlayerPadBindings *pad)
{
    int btn_i;
    int btn_ii;
    int btn_l;

    if (g_gtos_pad_cfg_dev_kind[port] != 2) {
        return 0;
    }
    btn_i = (unsigned char)pad->negcon.b[2];
    btn_ii = (unsigned char)pad->negcon.b[3];
    btn_l = (unsigned char)pad->negcon.b[4];
    if ((btn_i < 16) & (btn_ii < 16) & (btn_l < 16)) {
        return 0;
    }
    if (btn_i >= 16) {
        g_gtos_analog_calib_axis_mode = NEGCON_CALIB_ENTER_STEER_MIN;
    } else {
        g_gtos_analog_calib_axis_mode = NEGCON_CALIB_ENTER_ADJUST;
    }
    return 1;
}

/* NeGcon calibration page: moves the row cursor, skipping the rows of steering,
   accelerator or brake while that control is not bound to an analog axis (16 and up). */


int negcon_calib_move_cursor(int sel, PadState *pad, int slot, PlayerPadBindings *profile)
{
    int steer;
    int accel;
    int brake;
    int buttons;

    steer = (unsigned char)profile->negcon.b[2];
    accel = (unsigned char)profile->negcon.b[3];
    brake = (unsigned char)profile->negcon.b[4];
    switch (g_gtos_analog_calib_axis_mode) {
    case NEGCON_CALIB_ENTER_STEER_MIN:
    case NEGCON_CALIB_ENTER_STEER_MAX:
        return sel;
    }
    buttons = pad->trig | pad->rep;
    if (buttons & 0x10) {
        menu_play_sfx(MENU_SFX_CURSOR);
        sel--;
        switch (sel) {
        case NEGCON_CALIB_ROW_EXIT:
            sel = NEGCON_CALIB_ROW_BRAKE_LOCK;
            /* fallthrough */
        case NEGCON_CALIB_ROW_BRAKE_LOCK:
        case NEGCON_CALIB_ROW_BRAKE_MARGIN:
            if (brake >= 16) {
                break;
            }
            sel = NEGCON_CALIB_ROW_ACCEL_MARGIN;
            /* fallthrough */
        case NEGCON_CALIB_ROW_ACCEL_LOCK:
        case NEGCON_CALIB_ROW_ACCEL_MARGIN:
            if (accel >= 16) {
                break;
            }
            sel = NEGCON_CALIB_ROW_STEER_LOCK;
            /* fallthrough */
        case NEGCON_CALIB_ROW_STEER_CENTER:
        case NEGCON_CALIB_ROW_STEER_LOCK:
        case NEGCON_CALIB_ROW_STEER_MARGIN:
            if (steer >= 16) {
                break;
            }
            /* fallthrough */
        case NEGCON_CALIB_ROW_WRAP_TOP:
            sel = NEGCON_CALIB_ROW_EXIT;
            break;
        }
    } else if (buttons & 0x40) {
        menu_play_sfx(MENU_SFX_CURSOR);
        sel++;
        switch (sel) {
        case NEGCON_CALIB_ROW_WRAP_BOTTOM:
            sel = NEGCON_CALIB_ROW_STEER_CENTER;
            /* fallthrough */
        case NEGCON_CALIB_ROW_STEER_CENTER:
        case NEGCON_CALIB_ROW_STEER_LOCK:
        case NEGCON_CALIB_ROW_STEER_MARGIN:
            if (steer >= 16) {
                break;
            }
            sel = NEGCON_CALIB_ROW_ACCEL_LOCK;
            /* fallthrough */
        case NEGCON_CALIB_ROW_ACCEL_LOCK:
        case NEGCON_CALIB_ROW_ACCEL_MARGIN:
            if (accel >= 16) {
                break;
            }
            sel = NEGCON_CALIB_ROW_BRAKE_LOCK;
            /* fallthrough */
        case NEGCON_CALIB_ROW_BRAKE_LOCK:
        case NEGCON_CALIB_ROW_BRAKE_MARGIN:
            if (brake >= 16) {
                break;
            }
            sel = NEGCON_CALIB_ROW_EXIT;
            break;
        }
    }
    return sel;
}
