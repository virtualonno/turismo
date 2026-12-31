#include "gt_config.h"
#include "input/keyboard.h"
#include "ui/scroll_menu.h"
#include "ui/ui_decls.h"


#if GT_LOCALE_WEST
/* Setting-name keyboard and scroll menu for saved replays. */
char setting_name_keyboard[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 17, 0, 0, 0, 0, 0 };
struct ScrollMenu replay_list_menu = { 0, 0, 0, 4, 0, 0, 36, 4, 1, 0, 0, 0 };

void setting_name_draw(int ot, int x, int y, int state, int shade)
{
    keyboard_draw(ot, (KbState *)setting_name_keyboard, x + 0x20, y + 0x30, shade);
}
#endif
