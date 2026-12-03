#include "gtos_internal.h"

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
