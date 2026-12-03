#include "keyboard.h"
#include "scroll_menu.h"

void keyboard_draw(int ot, KbState *edit, int x, int y, int shade);

#ifdef VERSION_US
char setting_name_keyboard[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 17, 0, 0, 0, 0, 0 };
struct ScrollMenu replay_list_menu = { 0, 0, 0, 4, 0, 0, 36, 4, 1, 0, 0, 0 };
asm("\t.globl g_gtmain_mc_replay_list_menu\ng_gtmain_mc_replay_list_menu = replay_list_menu\n"
    "\t.globl g_gtmain_mc_replay_list_cursor\ng_gtmain_mc_replay_list_cursor = replay_list_menu + 1\n"
    "\t.globl g_gtmain_mc_replay_list_visible\ng_gtmain_mc_replay_list_visible = replay_list_menu + 2\n"
    "\t.globl g_gtmain_mc_replay_list_items_ptr\ng_gtmain_mc_replay_list_items_ptr = replay_list_menu + 4\n");
void setting_name_draw_us(int ot, int x, int y, int state, int shade)
{
    int kb_x;

    kb_x = x + 0x20;
    keyboard_draw(ot, (KbState *)setting_name_keyboard, kb_x, y + 0x30, shade);
}
#ifdef VERSION_US

#endif
#endif

/* Setting-name keyboard and scroll menu for saved replays. */
#ifdef VERSION_EU
char setting_name_keyboard[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 17, 0, 0, 0, 0, 0 };

struct ScrollMenu replay_list_menu = { 0, 0, 0, 4, 0, 0, 36, 4, 1, 0, 0, 0 };
asm("\t.globl g_gtmain_mc_replay_list_menu\ng_gtmain_mc_replay_list_menu = replay_list_menu\n"
    "\t.globl g_gtmain_mc_replay_list_cursor\ng_gtmain_mc_replay_list_cursor = replay_list_menu + 1\n"
    "\t.globl g_gtmain_mc_replay_list_visible\ng_gtmain_mc_replay_list_visible = replay_list_menu + 2\n"
    "\t.globl g_gtmain_mc_replay_list_items_ptr\ng_gtmain_mc_replay_list_items_ptr = replay_list_menu + 4\n");
void setting_name_draw_eu(int ot, int x, int y, int draw_state, int shade)
{
    keyboard_draw(ot, (KbState *)setting_name_keyboard, x + 0x20, y + 0x30, shade);
}

#endif
