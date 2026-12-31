#include "../pad_bind_actions.h"
#include "../pad_config.h"
#include "pad_digital_binding.h"
#include "../gtos_internal.h"

enum {
    NEGCON_B2A_BTN_L = 10,
    NEGCON_B2A_BTN_I = 14,
    NEGCON_B2A_BTN_II = 15,
    NEGCON_B2A_AXIS_I = 17,
    NEGCON_B2A_AXIS_II = 18,
    NEGCON_B2A_AXIS_L = 19
};

int negcon_btn_to_axis(int code)
{
    switch (code) {
    case NEGCON_B2A_BTN_I:
        code = NEGCON_B2A_AXIS_I;
        break;
    case NEGCON_B2A_BTN_II:
        code = NEGCON_B2A_AXIS_II;
        break;
    case NEGCON_B2A_BTN_L:
        code = NEGCON_B2A_AXIS_L;
        break;
    }
    return code;
}

enum {
    NEGCON_A2B_BTN_L = 10,
    NEGCON_A2B_BTN_I = 14,
    NEGCON_A2B_BTN_II = 15,
    NEGCON_A2B_AXIS_I = 17,
    NEGCON_A2B_AXIS_II = 18,
    NEGCON_A2B_AXIS_L = 19
};

int negcon_axis_to_btn(int code)
{
    switch (code) {
    case NEGCON_A2B_AXIS_I:
        code = NEGCON_A2B_BTN_I;
        break;
    case NEGCON_A2B_AXIS_II:
        code = NEGCON_A2B_BTN_II;
        break;
    case NEGCON_A2B_AXIS_L:
        code = NEGCON_A2B_BTN_L;
        break;
    }
    return code;
}

/* Restores one pad type's default bindings, leaving its axis settings. */


void pad_reset_default_bindings(struct PadConfig *cfg, int kind)
{
    switch (kind) {
    case PAD_KIND_DIGITAL:
        cfg->digital = k_gtos_default_digital_ctrl_cfg;
        break;
    case PAD_KIND_NEGCON:
        cfg->negcon.bindings = k_gtos_default_negcon_ctrl_cfg.bindings;
        break;
    case PAD_KIND_ANALOG:
        cfg->analog.bindings = k_gtos_default_analog_ctrl_cfg.bindings;
        break;
    }
}

void pad_replace_digital_binding(int old_btn, int new_btn, PadActionMap *map)
{
    if (map->button[PAD_ACTION_ACCEL] == old_btn) {
        map->button[PAD_ACTION_ACCEL] = new_btn;
    } else if (map->button[PAD_ACTION_BRAKE] == old_btn) {
        map->button[PAD_ACTION_BRAKE] = new_btn;
    } else if (map->button[PAD_ACTION_REVERSE] == old_btn) {
        map->button[PAD_ACTION_REVERSE] = new_btn;
    } else if (map->button[PAD_ACTION_SIDE_BRAKE] == old_btn) {
        map->button[PAD_ACTION_SIDE_BRAKE] = new_btn;
    } else if (map->button[PAD_ACTION_SHIFT_UP] == old_btn) {
        map->button[PAD_ACTION_SHIFT_UP] = new_btn;
    } else if (map->button[PAD_ACTION_SHIFT_DOWN] == old_btn) {
        map->button[PAD_ACTION_SHIFT_DOWN] = new_btn;
    } else if (map->button[PAD_ACTION_REAR_VIEW] == old_btn) {
        map->button[PAD_ACTION_REAR_VIEW] = new_btn;
    } else if (map->button[PAD_ACTION_VIEW_CHANGE] == old_btn) {
        map->button[PAD_ACTION_VIEW_CHANGE] = new_btn;
    }
}
