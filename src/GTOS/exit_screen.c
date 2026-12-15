#include "gt_config.h"
#include "gtos_internal.h"

#if GT_LOCALE_WEST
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
#else
#include "gtos_internal.h"
#endif

int exit_screen_draw(void)
{
    return 0;
}

int exit_screen_enter(void)
{
    *(char *)&g_gtos_root_transition_timer = 0x18;
    return 0;
}
