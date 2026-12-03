#include "keyboard_input.h"
#include "gtmain_internal.h"

void mc_setting_name_init(char *buf, int slot)
{
    char *p = buf + 512;
    gtmain_keyboard_state_init((KbState *)g_gtmain_setting_name_kb_state, 17, 256, g_gtmain_setting_name_input_buf);
    if (slot >= 0) {
        keyboard_set_text((KbState *)g_gtmain_setting_name_kb_state, p + slot * 116);
    }
}
