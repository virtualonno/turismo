#include "keyboard_input.h"
#include "gtmain_internal.h"

enum {
    SETTING_KB_CANCEL = -2,
    SETTING_KB_ACTIVE = -1,
    SETTING_KB_CONFIRM = 0
};

int mc_setting_name_input(int input_buttons)
{
    int status = SETTING_KB_ACTIVE;

    switch (keyboard_input((KbState *)g_gtmain_setting_name_kb_state, (unsigned short *)input_buttons)) {
    case SETTING_KB_CANCEL:
        status = SETTING_KB_CANCEL;
        break;
    case SETTING_KB_CONFIRM:
        status = SETTING_KB_CONFIRM;
        break;
    }
    return status;
}
asm("\t.globl\tsetting_name_input\nsetting_name_input = mc_setting_name_input\n");
