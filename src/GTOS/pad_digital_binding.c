/* Digital pad bindings in the options screen. */
#include "pad_digital_binding.h"
#include "pad_bind_actions.h"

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


void pad_replace_digital_binding(int old_btn, int new_btn, unsigned char *bindings)
{
    if (((PadActionMap *)bindings)->button[PAD_ACTION_ACCEL] == old_btn) {
        ((PadActionMap *)bindings)->button[PAD_ACTION_ACCEL] = new_btn;
    } else if (((PadActionMap *)bindings)->button[PAD_ACTION_BRAKE] == old_btn) {
        ((PadActionMap *)bindings)->button[PAD_ACTION_BRAKE] = new_btn;
    } else if (((PadActionMap *)bindings)->button[PAD_ACTION_REVERSE] == old_btn) {
        ((PadActionMap *)bindings)->button[PAD_ACTION_REVERSE] = new_btn;
    } else if (((PadActionMap *)bindings)->button[PAD_ACTION_SIDE_BRAKE] == old_btn) {
        ((PadActionMap *)bindings)->button[PAD_ACTION_SIDE_BRAKE] = new_btn;
    } else if (((PadActionMap *)bindings)->button[PAD_ACTION_SHIFT_UP] == old_btn) {
        ((PadActionMap *)bindings)->button[PAD_ACTION_SHIFT_UP] = new_btn;
    } else if (((PadActionMap *)bindings)->button[PAD_ACTION_SHIFT_DOWN] == old_btn) {
        ((PadActionMap *)bindings)->button[PAD_ACTION_SHIFT_DOWN] = new_btn;
    } else if (((PadActionMap *)bindings)->button[PAD_ACTION_REAR_VIEW] == old_btn) {
        ((PadActionMap *)bindings)->button[PAD_ACTION_REAR_VIEW] = new_btn;
    } else if (((PadActionMap *)bindings)->button[PAD_ACTION_VIEW_CHANGE] == old_btn) {
        ((PadActionMap *)bindings)->button[PAD_ACTION_VIEW_CHANGE] = new_btn;
    }
}
