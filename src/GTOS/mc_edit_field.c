#include "gt_config.h"
struct KbState;
void keyboard_draw(int ot, struct KbState *edit, int x, int y, int shade);

#if GT_LOCALE_WEST
extern char g_gtos_mc_osk_edit_state[];
#define MC_EDIT_FIELD_KBD g_gtos_mc_osk_edit_state
#else
char setting_name_keyboard[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 17, 0, 0, 0, 0, 0 };
#define MC_EDIT_FIELD_KBD setting_name_keyboard
#endif

void mc_edit_field_draw(int ot, int x, int y, int state, int shade)
{
    keyboard_draw(ot, (struct KbState *)MC_EDIT_FIELD_KBD, x + 0x20, y + 0x30, shade);
}
