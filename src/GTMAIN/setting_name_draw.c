#include "gt_config.h"
#include "keyboard.h"
#include "scroll_menu.h"

void keyboard_draw(int ot, KbState *edit, int x, int y, int shade);

#if GT_LOCALE_WEST
/* Setting-name keyboard and scroll menu for saved replays. */
char setting_name_keyboard[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 17, 0, 0, 0, 0, 0 };
struct ScrollMenu replay_list_menu = { 0, 0, 0, 4, 0, 0, 36, 4, 1, 0, 0, 0 };
asm("\t.globl g_gtmain_mc_replay_list_menu\ng_gtmain_mc_replay_list_menu = replay_list_menu\n"
    "\t.globl g_gtmain_mc_replay_list_cursor\ng_gtmain_mc_replay_list_cursor = replay_list_menu + 1\n"
    "\t.globl g_gtmain_mc_replay_list_visible\ng_gtmain_mc_replay_list_visible = replay_list_menu + 2\n"
    "\t.globl g_gtmain_mc_replay_list_items_ptr\ng_gtmain_mc_replay_list_items_ptr = replay_list_menu + 4\n");

void setting_name_draw(int ot, int x, int y, int state, int shade)
{
    keyboard_draw(ot, (KbState *)setting_name_keyboard, x + 0x20, y + 0x30, shade);
}
#endif
