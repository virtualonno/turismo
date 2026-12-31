#include "../keyboard_input.h"
#include "memcard/mc_screen_state.h"
#include "../gtmain_internal.h"

enum {
    SETTING_KB_CANCEL = -2,
    SETTING_KB_ACTIVE = -1,
    SETTING_KB_CONFIRM = 0
};

int setting_name_input(int input_buttons)
{
    int status = SETTING_KB_ACTIVE;

    switch (keyboard_input((KbState *)setting_name_keyboard, (unsigned short *)input_buttons)) {
    case SETTING_KB_CANCEL:
        status = SETTING_KB_CANCEL;
        break;
    case SETTING_KB_CONFIRM:
        status = SETTING_KB_CONFIRM;
        break;
    }
    return status;
}

char *name_input_buffer(void)
{
    return g_gtmain_kb_text_buffer;
}
