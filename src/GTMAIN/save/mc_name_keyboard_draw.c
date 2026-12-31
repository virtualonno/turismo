#include "gt_config.h"
#include "ui/scroll_menu.h"
#include "ui/ui_decls.h"
struct KbState;
#if GT_LOCALE_WEST
char g_gtmain_replay_title_kb_state[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 31, 0, 0, 0, 0, 0 };
#define MC_EDIT_FIELD_KB g_gtmain_replay_title_kb_state
#else
char setting_name_keyboard[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 17, 0, 0, 0, 0, 0 };
struct ScrollMenu replay_list_menu = { 0, 0, 0, 4, 0, 0, 36, 4, 1, 0, 0, 0 };
#define MC_EDIT_FIELD_KB setting_name_keyboard
#endif

void mc_edit_field_draw(int ot, int x, int y, int state, int shade)
{
    int kb_x;

    kb_x = x + 0x20;
    keyboard_draw(ot, (int)MC_EDIT_FIELD_KB, kb_x, y + 0x30, shade);
}

