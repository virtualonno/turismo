#include "gt_config.h"
#include "gtmenu_internal.h"
#include "gtos_state.h"

void garage_unpack_car_ids(void);
void garage_pack_car_ids(void);

#if GT_LOCALE_US
int credits_get(void);
void credits_set(int);
#endif

#if GT_LOCALE_WEST
int gtmenu_exit_to_exe_west(void);
#else
void gtmenu_hw_shutdown(void);
void *cd_load_file_retry(char *path, void *buf, unsigned int size, unsigned int out_len);
void gtosExit(GtosSpuState *);
int exec_overlay_image(int);
void heap_init(void);
#endif


int main(int argc, char **argv)
{
#if GT_LOCALE_JP
    char *exe;
    int image;

#endif
    gtmenu_hw_init();
    if (game_day_get() == 0) {
        save_state_reset();
    } else {
        garage_unpack_car_ids();
        if (credits_get() > 2000000000) {
            credits_set(2000000000);
        }
    }
    gtmenu_run();
    {
        unsigned int *p = &g_gtmenu_unlock_flags;
        *p |= 0x10c40037;
    }
    garage_pack_car_ids();
#if GT_LOCALE_WEST
    return gtmenu_exit_to_exe_west();
#else
    if (g_gtmenu_exit_flags & 1) {
        exe = "gtos.exe";
    } else {
        exe = "gtos.exe";
        if (g_gtmenu_exit_flags & 2) {
            exe = "gtmain.exe";
        }
    }
    heap_init();
    image = (int)cd_load_file_retry(exe, 0, 0, 0);
    gtosExit((GtosSpuState *)g_gtmenu_gtos_player_state);
    gtmenu_hw_shutdown();
    return exec_overlay_image(image);
#endif
}

struct GtosSpuState;
void gtosExit(struct GtosSpuState *state);

static void gtmenu_exit_save_state(void)
{
    unsigned int *flags;

    gtmenu_cleanup();
    flags = &((GtosSpuState *)(void *)g_gtmenu_gtos_player_state)->unlock_flags;
    *flags |= 0x10c40037U;
    gtosExit((GtosSpuState *)g_gtmenu_gtos_player_state);
    gtmenu_hw_shutdown();
    handoff_state_and_reboot((char *)g_gtmenu_gtos_player_state);
}
