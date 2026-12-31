#include "gt_config.h"
#include "cd/cd_decls.h"
#include "system/heap.h"
#include "system/system_decls.h"
#include "../gtmenu_data_externs.h"
#include "../gtmenu_internal.h"
#if GT_LOCALE_WEST
#include "system/gtos_state.h"
void gtmenu_hw_shutdown(void);
int exec_overlay_image(int);

int gtmenu_exit_to_exe_west(void)
{
    char *exe;
    int image;

    if (g_gtmenu_exit_flags & 1) {
        exe = "gtos.exe";
    } else {
        int flags = g_gtmenu_exit_flags;

        exe = "gtos.exe";
        if (flags & 2) {
            exe = "gtmain.exe";
        }
    }
    heap_init();
    image = (int)cd_load_file_retry(exe, 0, 0, 0);
    gtosExit((GtosSpuState *)g_gtmenu_intl_gtos_player_state);
    gtmenu_hw_shutdown();
    return exec_overlay_image(image);
}
#endif
