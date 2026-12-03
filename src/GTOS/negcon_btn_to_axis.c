#include "gtos_internal.h"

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
