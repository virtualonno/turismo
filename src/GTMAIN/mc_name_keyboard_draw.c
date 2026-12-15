#include "gt_config.h"
struct KbState;
void keyboard_draw(int ot, struct KbState *edit, int x, int y, int shade);
#if GT_LOCALE_WEST
char g_gtmain_replay_title_kb_state[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 31, 0, 0, 0, 0, 0 };
#define MC_EDIT_FIELD_KB g_gtmain_replay_title_kb_state
#else
char setting_name_keyboard[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 17, 0, 0, 0, 0, 0 };
#include "scroll_menu.h"
struct ScrollMenu replay_list_menu = { 0, 0, 0, 4, 0, 0, 36, 4, 1, 0, 0, 0 };
asm("\t.globl g_gtmain_mc_replay_list_menu\ng_gtmain_mc_replay_list_menu = replay_list_menu\n"
    "\t.globl g_gtmain_mc_replay_list_cursor\ng_gtmain_mc_replay_list_cursor = replay_list_menu + 1\n"
    "\t.globl g_gtmain_mc_replay_list_visible\ng_gtmain_mc_replay_list_visible = replay_list_menu + 2\n"
    "\t.globl g_gtmain_mc_replay_list_items_ptr\ng_gtmain_mc_replay_list_items_ptr = replay_list_menu + 4\n");
#define MC_EDIT_FIELD_KB setting_name_keyboard
#endif

void mc_edit_field_draw(int ot, int x, int y, int state, int shade)
{
    int kb_x;

    kb_x = x + 0x20;
    keyboard_draw(ot, (int)MC_EDIT_FIELD_KB, kb_x, y + 0x30, shade);
}

