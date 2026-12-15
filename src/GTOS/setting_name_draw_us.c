/* Setting name entry (North America): the on-screen keyboard's edit state and its draw routine. */
#include "gt_config.h"
#if GT_LOCALE_US
struct KbState;
char setting_name_keyboard[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 17, 0, 0, 0, 0, 0 };
void keyboard_draw(int ot, struct KbState *edit, int x, int y, int shade);
void setting_name_draw(int ot, int x, int y, int fb_y, int shade)
{
    keyboard_draw(ot, (struct KbState *)setting_name_keyboard, x + 32, y + 48, shade);
}
#endif

#if GT_LOCALE_US
enum {
    SETTING_NAME_US_KB_CANCEL = -2,
    SETTING_NAME_US_KB_ACTIVE = -1,
    SETTING_NAME_US_KB_DONE = 0
};

struct KbState;
extern char setting_name_keyboard[16];
int keyboard_input_update(struct KbState *kb, int pad_arg);
int setting_name_input(int input_buttons)
{
    int status = SETTING_NAME_US_KB_ACTIVE;

    switch (keyboard_input_update((struct KbState *)setting_name_keyboard, input_buttons)) {
    case SETTING_NAME_US_KB_CANCEL:
        status = SETTING_NAME_US_KB_CANCEL;
        break;
    case SETTING_NAME_US_KB_DONE:
        status = SETTING_NAME_US_KB_DONE;
        break;
    }
    return status;
}
#endif
