#ifdef VERSION_EU
#include "gt_screen_descriptor.h"

int root_screen_update(void);
int root_screen_draw(void);
int root_screen_enter(void);
int root_screen_return(void);
int exit_screen_update(void);
int exit_screen_draw(void);
int exit_screen_enter(void);
int menu_screen_noop(void);

struct GTScreenDescriptor g_gtos_root_screen = {
    0x200, 0, root_screen_update, root_screen_draw, root_screen_enter, root_screen_return, 0
};
struct GTScreenDescriptor g_gtos_exit_screen = {
    0x200, 0, exit_screen_update, exit_screen_draw, exit_screen_enter, menu_screen_noop, 0
};
asm(
    "\t.globl\tg_gtos_root_screen_western\ng_gtos_root_screen_western = g_gtos_root_screen\n"
    "\t.globl\tg_gtos_exit_screen_eu\ng_gtos_exit_screen_eu = g_gtos_exit_screen\n"
);

int exit_screen_draw(void)
{
    return 0;
}
#endif
