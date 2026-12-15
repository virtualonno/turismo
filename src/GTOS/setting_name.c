#include "gt_config.h"
#include "keyboard_state.h"
#include "gtos_internal.h"

void setting_name_open(char *buf, int slot)
{
    char *settings = buf + 512;
    keyboard_state_init((KbState *)setting_name_keyboard, 17, 256, g_gtos_setting_name_buf);
    if (slot >= 0) {
        kb_set_text((KbState *)setting_name_keyboard, settings + slot * 116);
    }
}

#if GT_LOCALE_EU
char setting_name_keyboard[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 17, 0, 0, 0, 0, 0 };
void keyboard_draw(int ot, KbState *edit, int x, int y, int shade);
void setting_name_draw(int ot, int x, int y, int state, int shade)
{
    int draw_x;

    draw_x = x + 0x20;
    keyboard_draw(ot, (KbState *)setting_name_keyboard, draw_x, y + 0x30, shade);
}
#endif

#if GT_LOCALE_EU
enum {
    SETTING_NAME_EU_KB_CANCEL = -2,
    SETTING_NAME_EU_KB_ACTIVE = -1,
    SETTING_NAME_EU_KB_DONE = 0
};

int setting_name_input(int buttons)
{
    int status = SETTING_NAME_EU_KB_ACTIVE;

    switch (keyboard_input_update((KbState *)setting_name_keyboard, buttons)) {
    case SETTING_NAME_EU_KB_CANCEL:
        status = SETTING_NAME_EU_KB_CANCEL;
        break;
    case SETTING_NAME_EU_KB_DONE:
        status = SETTING_NAME_EU_KB_DONE;
        break;
    }
    return status;
}
#endif
