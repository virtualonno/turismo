#include <strings.h>
#include "ui/menu_context.h"
#include "../gtos_internal.h"
#include "ui/ui_decls.h"

int invoke_callback(int (*fn)(void))
{
    return fn();
}

#define MENU_STRIP_PREFIX strip_arcade_prefix
#define MENU_ACTIVE g_gtos_active_menu_ctx
#define MENU_POP menu_pop_screen
#define MENU_REPLACE_STATIC
#define MENU_REPLACE menu_replace_screen
#include "ui/menu_stack.inc"
#undef MENU_STRIP_PREFIX
#undef MENU_ACTIVE
#undef MENU_POP
#undef MENU_REPLACE
#undef MENU_REPLACE_STATIC

/* Menu colours: palette entry index as packed 0xBBGGRR, scaled by level out of 255. */
#include "ui/menu_palette.inc"
