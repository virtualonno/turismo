#include "audio/menu_sfx.h"
#include "input/player_pad.h"
#include "../pad_config.h"
#include "../gtos_internal.h"
#include "input/input_decls.h"

enum NegconCalibAxisMode {
    NEGCON_CALIB_STEER_LO,
    NEGCON_CALIB_STEER_HI,
    NEGCON_CALIB_ADJUST,
    NEGCON_CALIB_IDLE
};

enum NegconCalibRow {
    NEGCON_ROW_STEER_CENTER,
    NEGCON_ROW_STEER_MAX,
    NEGCON_ROW_STEER_DEADZONE,
    NEGCON_ROW_ACCEL_HI,
    NEGCON_ROW_ACCEL_LO,
    NEGCON_ROW_BRAKE_HI,
    NEGCON_ROW_BRAKE_LO,
    NEGCON_ROW_EXIT
};


/* Captures neGcon steering endpoints and steps center, dead-zone, max-offset, and pedal bounds within [0..255] via D-pad or live axis sample. */
int negcon_calib_update(int sel, PadState *primary_input, PadState *secondary_input, int slot, struct PadConfig *profile)
{
    int ret = 0;
    int set_val = 0;
    struct AnalogPadConfig *cfg = &profile->analog;
    int kind = g_gtos_pad_cfg_dev_kind[slot];
    unsigned char *buf = g_gtos_pad_cfg_raw_bufs[slot];
    int recalib = 0;
    unsigned short btn;
    int val;
    int lo;
    int hi;
    int axis;

    if ((g_gtos_analog_calib_axis_mode == NEGCON_CALIB_STEER_LO || g_gtos_analog_calib_axis_mode == NEGCON_CALIB_STEER_HI) && ((primary_input->trig | secondary_input->trig) & 0x9000)) {
        menu_play_sfx(MENU_SFX_CANCEL);
        g_gtos_analog_calib_axis_mode = NEGCON_CALIB_IDLE;
        return -1;
    }

    btn = primary_input->trig;
    if (kind != 2) {
        menu_play_sfx(MENU_SFX_ERROR);
        g_gtos_analog_calib_axis_mode = NEGCON_CALIB_IDLE;
        return -1;
    }

    axis = cfg->bindings.button[PAD_ACTION_STEER];
    val = (buf + axis)[-12];
    switch (g_gtos_analog_calib_axis_mode) {
    case NEGCON_CALIB_STEER_LO:
        if (btn & 0x800) {
            menu_play_sfx(MENU_SFX_CONFIRM);
            g_gtos_negcon_calib_lo = val;
            g_gtos_analog_calib_axis_mode = NEGCON_CALIB_STEER_HI;
        }
        return ret;
    case NEGCON_CALIB_STEER_HI:
        if (btn & 0x800) {
            menu_play_sfx(MENU_SFX_CONFIRM);
            g_gtos_negcon_calib_hi = val;
            lo = min_int(g_gtos_negcon_calib_lo, g_gtos_negcon_calib_hi);
            hi = max_int(g_gtos_negcon_calib_lo, g_gtos_negcon_calib_hi);
            g_gtos_negcon_calib_lo = lo;
            g_gtos_negcon_calib_hi = hi;
            g_gtos_analog_calib_axis_mode = NEGCON_CALIB_ADJUST;
            recalib = 1;
            break;
        }
        return ret;
    default:
        {
            switch (sel) {
            case NEGCON_ROW_STEER_CENTER:
            case NEGCON_ROW_STEER_MAX:
            case NEGCON_ROW_STEER_DEADZONE:
                axis = cfg->bindings.button[PAD_ACTION_STEER];
                break;
            case NEGCON_ROW_ACCEL_HI:
            case NEGCON_ROW_ACCEL_LO:
                axis = cfg->bindings.button[PAD_ACTION_ACCEL];
                break;
            case NEGCON_ROW_BRAKE_HI:
            case NEGCON_ROW_BRAKE_LO:
                axis = cfg->bindings.button[PAD_ACTION_BRAKE];
                break;
            default:
                axis = 0;
                break;
            }
            if (axis >= 16 && (btn & 0x800)) {
                set_val = 1;
                val = (buf + axis)[-12];
            }
            btn = (primary_input->trig | primary_input->rep) | (secondary_input->trig | secondary_input->rep);
            switch (sel) {
            case NEGCON_ROW_STEER_CENTER:
                lo = max_int(64, g_gtos_negcon_calib_lo);
                hi = min_int(192, g_gtos_negcon_calib_hi);
                cfg->calib.steer_center = step_clamped_value(cfg->calib.steer_center, lo, hi, btn & 0x80, btn & 0x20);
                if (set_val) {
                    menu_play_sfx(MENU_SFX_CONFIRM);
                    cfg->calib.steer_center = clamp_int(val, lo, hi);
                }
                recalib = 1;
                break;
            case NEGCON_ROW_STEER_MAX:
                cfg->calib.steer_max_offset = step_clamped_value(cfg->calib.steer_max_offset, cfg->calib.steer_dead_zone, 127, btn & 0x80, btn & 0x20);
                if (set_val) {
                    menu_play_sfx(MENU_SFX_CONFIRM);
                    val -= cfg->calib.steer_center;
                    if (val < 0) {
                        val = -val;
                    }
                    cfg->calib.steer_max_offset = clamp_int(val, cfg->calib.steer_dead_zone, 127);
                }
                recalib = 1;
                break;
            case NEGCON_ROW_STEER_DEADZONE:
                cfg->calib.steer_dead_zone = step_clamped_value(cfg->calib.steer_dead_zone, 0, cfg->calib.steer_max_offset, btn & 0x80, btn & 0x20);
                if (set_val) {
                    menu_play_sfx(MENU_SFX_CONFIRM);
                    val -= cfg->calib.steer_center;
                    if (val < 0) {
                        val = -val;
                    }
                    cfg->calib.steer_dead_zone = clamp_int(val, 0, cfg->calib.steer_max_offset);
                }
                recalib = 1;
                break;
            case NEGCON_ROW_ACCEL_LO:
                cfg->calib.accel_lo = step_clamped_value(cfg->calib.accel_lo, 1, cfg->calib.accel_hi - 1, btn & 0x80, btn & 0x20);
                if (set_val) {
                    menu_play_sfx(MENU_SFX_CONFIRM);
                    cfg->calib.accel_lo = clamp_int(val, 1, cfg->calib.accel_hi - 1);
                }
                break;
            case NEGCON_ROW_ACCEL_HI:
                cfg->calib.accel_hi = step_clamped_value(cfg->calib.accel_hi, cfg->calib.accel_lo + 1, 255, btn & 0x80, btn & 0x20);
                if (set_val) {
                    menu_play_sfx(MENU_SFX_CONFIRM);
                    cfg->calib.accel_hi = clamp_int(val, cfg->calib.accel_lo + 1, 255);
                }
                break;
            case NEGCON_ROW_BRAKE_LO:
                cfg->calib.brake_lo = step_clamped_value(cfg->calib.brake_lo, 1, cfg->calib.brake_hi - 1, btn & 0x80, btn & 0x20);
                if (set_val) {
                    menu_play_sfx(MENU_SFX_CONFIRM);
                    cfg->calib.brake_lo = clamp_int(val, 1, cfg->calib.brake_hi - 1);
                }
                break;
            case NEGCON_ROW_BRAKE_HI:
                cfg->calib.brake_hi = step_clamped_value(cfg->calib.brake_hi, cfg->calib.brake_lo + 1, 255, btn & 0x80, btn & 0x20);
                if (set_val) {
                    menu_play_sfx(MENU_SFX_CONFIRM);
                    cfg->calib.brake_hi = clamp_int(val, cfg->calib.brake_lo + 1, 255);
                }
                break;
            case NEGCON_ROW_EXIT:
                if ((primary_input->trig | secondary_input->trig) & 0x6000) {
                    menu_play_sfx(MENU_SFX_CONFIRM);
                    ret = -1;
                    g_gtos_analog_calib_axis_mode = NEGCON_CALIB_IDLE;
                }
                break;
            }
        }
        break;
    }

    if (recalib) {
        int c = cfg->calib.steer_center;
        int dz = cfg->calib.steer_dead_zone;
        int mx = cfg->calib.steer_max_offset;
        negcon_clamp_steer_range(&c, &dz, &mx, g_gtos_negcon_calib_lo, g_gtos_negcon_calib_hi);
        cfg->calib.steer_center = c;
        cfg->calib.steer_dead_zone = dz;
        cfg->calib.steer_max_offset = mx;
    }

    return ret;
}
