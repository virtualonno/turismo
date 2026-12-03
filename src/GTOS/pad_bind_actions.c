/* Options-screen controller set-up: binds the pressed button to the selected row
 * for the digital pad, the analog pad and the NeGcon, swapping out its old owner. */
#include <sys/types.h>
#include <stdio.h>
#include "pad_digital_binding.h"
#include "pad_bind_actions.h"
#include "gtos_internal.h"

enum {
    PAD_ACTION_REAR_VIEW = 0,
    PAD_ACTION_VIEW_CHANGE = 1,
    PAD_ACTION_STEER = 2,
    PAD_ACTION_ACCEL = 3,
    PAD_ACTION_BRAKE = 4,
    PAD_ACTION_REVERSE = 5,
    PAD_ACTION_SHIFT_UP = 6,
    PAD_ACTION_SHIFT_DOWN = 7,
    PAD_ACTION_SIDE_BRAKE = 8
};

enum {
    PAD_ROW_STEER = 2,
    PAD_ROW_ACCEL = 3,
    PAD_ROW_BRAKE = 4,
    PAD_ROW_REVERSE = 5,
    PAD_ROW_SIDE_BRAKE = 6,
    PAD_ROW_SHIFT_UP = 7,
    PAD_ROW_SHIFT_DOWN = 8,
    PAD_ROW_REAR_VIEW = 9,
    PAD_ROW_VIEW_CHANGE = 10
};

enum {
    PAD_CODE_DPAD_STEER = 7,
    PAD_CODE_ANALOG_BASE = 16,
    PAD_CODE_STICK_L_X = 16,
    PAD_CODE_STICK_R_X = 18
};

enum {
    PAD_CYCLE_DIR_PREV = -1,
    PAD_CYCLE_DIR_NEXT = -2
};


static unsigned char k_gtos_analog_stick_axis_codes[12] = {
    0xfe, 0x11, 0x10, 0x13, 0x12, 0x11, 0x10, 0x13, 0x12, 0x00, 0x00, 0x00,
};
static StickRange k_gtos_analog_stick_accel_bounds[10] = {
    { 0, 0 },
    { 8, 91 },
    { 8, 91 },
    { 8, 91 },
    { 8, 91 },
    { -91, -9 },
    { -91, -9 },
    { -91, -9 },
    { -91, -9 },
    { 0, 0 },
};
static StickRange k_gtos_analog_stick_brake_bounds[10] = {
    { 0, 0 },
    { -91, -9 },
    { -91, -9 },
    { -91, -9 },
    { -91, -9 },
    { 8, 91 },
    { 8, 91 },
    { 8, 91 },
    { 8, 91 },
    { 0, 0 },
};
static void pad_replace_analog_binding(int old_btn, int new_btn, AnalogBindings *bind);
static void pad_replace_negcon_binding(int old_btn, int new_btn, PadActionMap *map);

int pad_bind_digital_action(int row, int btn, unsigned char *bindings)
{
    PadActionMap *map = (PadActionMap *)bindings;
    int changed = 1;

    switch (row) {
    case PAD_ROW_ACCEL:
        pad_replace_digital_binding(btn, map->button[PAD_ACTION_ACCEL], map->button);
        map->button[PAD_ACTION_ACCEL] = btn;
        break;
    case PAD_ROW_BRAKE:
        pad_replace_digital_binding(btn, map->button[PAD_ACTION_BRAKE], map->button);
        map->button[PAD_ACTION_BRAKE] = btn;
        break;
    case PAD_ROW_REVERSE:
        pad_replace_digital_binding(btn, map->button[PAD_ACTION_REVERSE], map->button);
        map->button[PAD_ACTION_REVERSE] = btn;
        break;
    case PAD_ROW_SIDE_BRAKE:
        pad_replace_digital_binding(btn, map->button[PAD_ACTION_SIDE_BRAKE], map->button);
        map->button[PAD_ACTION_SIDE_BRAKE] = btn;
        break;
    case PAD_ROW_SHIFT_UP:
        pad_replace_digital_binding(btn, map->button[PAD_ACTION_SHIFT_UP], map->button);
        map->button[PAD_ACTION_SHIFT_UP] = btn;
        break;
    case PAD_ROW_SHIFT_DOWN:
        pad_replace_digital_binding(btn, map->button[PAD_ACTION_SHIFT_DOWN], map->button);
        map->button[PAD_ACTION_SHIFT_DOWN] = btn;
        break;
    case PAD_ROW_REAR_VIEW:
        pad_replace_digital_binding(btn, map->button[PAD_ACTION_REAR_VIEW], map->button);
        map->button[PAD_ACTION_REAR_VIEW] = btn;
        break;
    case PAD_ROW_VIEW_CHANGE:
        pad_replace_digital_binding(btn, map->button[PAD_ACTION_VIEW_CHANGE], map->button);
        map->button[PAD_ACTION_VIEW_CHANGE] = btn;
        break;
    default:
        changed = 0;
        break;
    }
    printf("push %d::%d\n", row, btn);
    return changed;
}

int pad_cycle_analog_axis(int row, int key, AnalogBindings *bind)
{
    int changed = 1;

    switch (row) {
    case PAD_ROW_ACCEL:
    case PAD_ROW_BRAKE:
        if (bind->btn[PAD_ACTION_ACCEL] < PAD_CODE_ANALOG_BASE) {
            bind->saved_btns = (bind->btn[PAD_ACTION_ACCEL] << 4) | bind->btn[PAD_ACTION_BRAKE];
            switch (key) {
            case PAD_CYCLE_DIR_PREV:
                bind->stick_preset = 8;
                break;
            case PAD_CYCLE_DIR_NEXT:
                bind->stick_preset = 1;
                break;
            }
            bind->btn[PAD_ACTION_ACCEL] = k_gtos_analog_stick_axis_codes[bind->stick_preset];
            bind->btn[PAD_ACTION_BRAKE] = k_gtos_analog_stick_axis_codes[bind->stick_preset];
            bind->accel = k_gtos_analog_stick_accel_bounds[bind->stick_preset];
            bind->brake = k_gtos_analog_stick_brake_bounds[bind->stick_preset];
        } else {
            switch (key) {
            case PAD_CYCLE_DIR_PREV:
                --bind->stick_preset;
                break;
            case PAD_CYCLE_DIR_NEXT:
                if (++bind->stick_preset >= 9)
                    bind->stick_preset = 0;
                break;
            }
            if (bind->stick_preset == 0) {
                bind->btn[PAD_ACTION_ACCEL] = bind->saved_btns >> 4;
                bind->btn[PAD_ACTION_BRAKE] = bind->saved_btns & 15;
            } else {
                bind->btn[PAD_ACTION_ACCEL] = k_gtos_analog_stick_axis_codes[bind->stick_preset];
                bind->btn[PAD_ACTION_BRAKE] = k_gtos_analog_stick_axis_codes[bind->stick_preset];
                bind->accel = k_gtos_analog_stick_accel_bounds[bind->stick_preset];
                bind->brake = k_gtos_analog_stick_brake_bounds[bind->stick_preset];
            }
        }
        break;
    case PAD_ROW_STEER:
        switch (bind->btn[PAD_ACTION_STEER]) {
        case PAD_CODE_DPAD_STEER:
            switch (key) {
            case PAD_CYCLE_DIR_PREV:
                bind->btn[PAD_ACTION_STEER] = PAD_CODE_STICK_L_X;
                break;
            case PAD_CYCLE_DIR_NEXT:
                bind->btn[PAD_ACTION_STEER] = PAD_CODE_STICK_R_X;
                break;
            }
            break;
        case PAD_CODE_STICK_R_X:
            switch (key) {
            case PAD_CYCLE_DIR_PREV:
                bind->btn[PAD_ACTION_STEER] = PAD_CODE_DPAD_STEER;
                break;
            case PAD_CYCLE_DIR_NEXT:
                bind->btn[PAD_ACTION_STEER] = PAD_CODE_STICK_L_X;
                break;
            }
            break;
        case PAD_CODE_STICK_L_X:
            switch (key) {
            case PAD_CYCLE_DIR_PREV:
                bind->btn[PAD_ACTION_STEER] = PAD_CODE_STICK_R_X;
                break;
            case PAD_CYCLE_DIR_NEXT:
                bind->btn[PAD_ACTION_STEER] = PAD_CODE_DPAD_STEER;
                break;
            }
            break;
        default:
            bind->btn[PAD_ACTION_STEER] = PAD_CODE_STICK_R_X;
            break;
        }
        break;
    default:
        changed = 0;
        break;
    }
    return changed;
}

static void pad_replace_analog_binding(int old_btn, int new_btn, AnalogBindings *bind)
{
    unsigned char first = bind->btn[PAD_ACTION_ACCEL];

    if (first >= PAD_CODE_ANALOG_BASE) {
        unsigned char saved = bind->saved_btns;
        int hi = saved >> 4;
        unsigned char lo = saved & 15;

        if (hi == old_btn) {
            bind->saved_btns = lo | (new_btn << 4);
            return;
        }
        if (lo == old_btn) {
            bind->saved_btns = (hi << 4) | new_btn;
            return;
        }
    } else {
        if (first == old_btn) {
            bind->btn[PAD_ACTION_ACCEL] = new_btn;
            return;
        }
        if (bind->btn[PAD_ACTION_BRAKE] == old_btn) {
            bind->btn[PAD_ACTION_BRAKE] = new_btn;
            return;
        }
    }
    if (bind->btn[PAD_ACTION_REVERSE] == old_btn) {
        bind->btn[PAD_ACTION_REVERSE] = new_btn;
    } else if (bind->btn[PAD_ACTION_SIDE_BRAKE] == old_btn) {
        bind->btn[PAD_ACTION_SIDE_BRAKE] = new_btn;
    } else if (bind->btn[PAD_ACTION_SHIFT_UP] == old_btn) {
        bind->btn[PAD_ACTION_SHIFT_UP] = new_btn;
    } else if (bind->btn[PAD_ACTION_SHIFT_DOWN] == old_btn) {
        bind->btn[PAD_ACTION_SHIFT_DOWN] = new_btn;
    } else if (bind->btn[PAD_ACTION_REAR_VIEW] == old_btn) {
        bind->btn[PAD_ACTION_REAR_VIEW] = new_btn;
    } else if (bind->btn[PAD_ACTION_VIEW_CHANGE] == old_btn) {
        bind->btn[PAD_ACTION_VIEW_CHANGE] = new_btn;
    }
}

int pad_bind_analog_action(int row, int btn, AnalogBindings *bind)
{
    int changed = 1;
    /* Alias the leading button-map sub-struct into a callee-saved pointer so
     * bind stays in $a2 across the stick-preset revert before the helper call. */
    PadActionMap *slots = (PadActionMap *)bind->btn;

    switch (row) {
    case PAD_ROW_ACCEL:
        if (bind->btn[PAD_ACTION_ACCEL] >= PAD_CODE_ANALOG_BASE) {
            bind->stick_preset = 0;
            bind->btn[PAD_ACTION_ACCEL] = bind->saved_btns >> 4;
            bind->btn[PAD_ACTION_BRAKE] = bind->saved_btns & 15;
        }
        pad_replace_analog_binding(btn, slots->button[PAD_ACTION_ACCEL], bind);
        slots->button[PAD_ACTION_ACCEL] = btn;
        break;
    case PAD_ROW_BRAKE:
        if (bind->btn[PAD_ACTION_ACCEL] >= PAD_CODE_ANALOG_BASE) {
            bind->stick_preset = 0;
            bind->btn[PAD_ACTION_ACCEL] = bind->saved_btns >> 4;
            bind->btn[PAD_ACTION_BRAKE] = bind->saved_btns & 15;
        }
        pad_replace_analog_binding(btn, slots->button[PAD_ACTION_BRAKE], bind);
        slots->button[PAD_ACTION_BRAKE] = btn;
        break;
    case PAD_ROW_REVERSE:
        pad_replace_analog_binding(btn, slots->button[PAD_ACTION_REVERSE], bind);
        slots->button[PAD_ACTION_REVERSE] = btn;
        break;
    case PAD_ROW_SIDE_BRAKE:
        pad_replace_analog_binding(btn, slots->button[PAD_ACTION_SIDE_BRAKE], bind);
        slots->button[PAD_ACTION_SIDE_BRAKE] = btn;
        break;
    case PAD_ROW_SHIFT_UP:
        pad_replace_analog_binding(btn, slots->button[PAD_ACTION_SHIFT_UP], bind);
        slots->button[PAD_ACTION_SHIFT_UP] = btn;
        break;
    case PAD_ROW_SHIFT_DOWN:
        pad_replace_analog_binding(btn, slots->button[PAD_ACTION_SHIFT_DOWN], bind);
        slots->button[PAD_ACTION_SHIFT_DOWN] = btn;
        break;
    case PAD_ROW_REAR_VIEW:
        pad_replace_analog_binding(btn, slots->button[PAD_ACTION_REAR_VIEW], bind);
        slots->button[PAD_ACTION_REAR_VIEW] = btn;
        break;
    case PAD_ROW_VIEW_CHANGE:
        pad_replace_analog_binding(btn, slots->button[PAD_ACTION_VIEW_CHANGE], bind);
        slots->button[PAD_ACTION_VIEW_CHANGE] = btn;
        break;
    default:
        changed = 0;
        break;
    }
    printf("push %d::%d\n", row, btn);
    return changed;
}

int pad_toggle_negcon_steer(int row, int key, unsigned char *bindings)
{
    int changed = 1;
    PadActionMap *map = (PadActionMap *)bindings;

    if (row == PAD_ROW_STEER) {
        switch (map->button[PAD_ACTION_STEER]) {
        case PAD_CODE_DPAD_STEER:
            map->button[PAD_ACTION_STEER] = PAD_CODE_STICK_L_X;
            break;
        case PAD_CODE_STICK_L_X:
            map->button[PAD_ACTION_STEER] = PAD_CODE_DPAD_STEER;
            break;
        default:
            map->button[PAD_ACTION_STEER] = PAD_CODE_STICK_L_X;
            break;
        }
    } else {
        changed = 0;
    }
    return changed;
}

static void pad_replace_negcon_binding(int old_btn, int new_btn, PadActionMap *map)
{
    if (map->button[PAD_ACTION_ACCEL] == negcon_btn_to_axis(old_btn)) {
        map->button[PAD_ACTION_ACCEL] = negcon_btn_to_axis(new_btn);
    } else if (map->button[PAD_ACTION_BRAKE] == negcon_btn_to_axis(old_btn)) {
        map->button[PAD_ACTION_BRAKE] = negcon_btn_to_axis(new_btn);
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

int pad_bind_negcon_action(int row, int btn, unsigned char *bindings)
{
    PadActionMap *map = (PadActionMap *)bindings;
    int changed = 1;

    switch (row) {
    case PAD_ROW_ACCEL:
        pad_replace_negcon_binding(btn, negcon_axis_to_btn(map->button[PAD_ACTION_ACCEL]), map);
        map->button[PAD_ACTION_ACCEL] = negcon_btn_to_axis(btn);
        break;
    case PAD_ROW_BRAKE:
        pad_replace_negcon_binding(btn, negcon_axis_to_btn(map->button[PAD_ACTION_BRAKE]), map);
        map->button[PAD_ACTION_BRAKE] = negcon_btn_to_axis(btn);
        break;
    case PAD_ROW_REVERSE:
        pad_replace_negcon_binding(btn, map->button[PAD_ACTION_REVERSE], map);
        map->button[PAD_ACTION_REVERSE] = btn;
        break;
    case PAD_ROW_SIDE_BRAKE:
        pad_replace_negcon_binding(btn, map->button[PAD_ACTION_SIDE_BRAKE], map);
        map->button[PAD_ACTION_SIDE_BRAKE] = btn;
        break;
    case PAD_ROW_SHIFT_UP:
        pad_replace_negcon_binding(btn, map->button[PAD_ACTION_SHIFT_UP], map);
        map->button[PAD_ACTION_SHIFT_UP] = btn;
        break;
    case PAD_ROW_SHIFT_DOWN:
        pad_replace_negcon_binding(btn, map->button[PAD_ACTION_SHIFT_DOWN], map);
        map->button[PAD_ACTION_SHIFT_DOWN] = btn;
        break;
    case PAD_ROW_REAR_VIEW:
        pad_replace_negcon_binding(btn, map->button[PAD_ACTION_REAR_VIEW], map);
        map->button[PAD_ACTION_REAR_VIEW] = btn;
        break;
    case PAD_ROW_VIEW_CHANGE:
        pad_replace_negcon_binding(btn, map->button[PAD_ACTION_VIEW_CHANGE], map);
        map->button[PAD_ACTION_VIEW_CHANGE] = btn;
        break;
    default:
        changed = 0;
        break;
    }
    printf("push %d::%d\n", row, btn);
    return changed;
}
