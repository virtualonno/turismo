#include "../gtos_internal.h"

enum {
    SETTING_NAME_JP_KB_CANCEL = -2,
    SETTING_NAME_JP_KB_ACTIVE = -1,
    SETTING_NAME_JP_KB_DONE = 0
};

int setting_name_input(int input_bits)
{
    int result;
    int status;

    result = SETTING_NAME_JP_KB_ACTIVE;
    status = keyboard_input_update((struct KbState *)setting_name_keyboard, input_bits);
    switch (status) {
    case SETTING_NAME_JP_KB_CANCEL:
        result = SETTING_NAME_JP_KB_CANCEL;
        break;
    case SETTING_NAME_JP_KB_DONE:
        result = SETTING_NAME_JP_KB_DONE;
        break;
    }
    return result;
}
