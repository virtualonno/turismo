#include "gt_config.h"
#include "memcard/memcard_decls.h"
#include "ui/gt_screen_descriptor.h"
#include "ui/ui_decls.h"

static char s_replay_exit_timer[4];
asm("\t.globl\tg_gtos_replay_exit_timer\n"
    "g_gtos_replay_exit_timer = s_replay_exit_timer\n"
    "\t.globl\tg_gtos_fade_delay_timer_eu\n"
    "g_gtos_fade_delay_timer_eu = s_replay_exit_timer\n");

int mc_exit_delay_enter(void);

static int mc_exit_delay_update(void)
{
    int remaining_frames;

    remaining_frames = *(unsigned short *)s_replay_exit_timer - 0x1;
    *(short *)s_replay_exit_timer = remaining_frames;
    return 0 - (unsigned char)(remaining_frames << 0x10 < 1) & 7;
}

struct GTScreenDescriptor k_gtos_replay_launch_screen_desc = {
    0x200,
    0,
    (int (*)(void))mc_exit_delay_update,
    (void (*)(int))mc_exit_delay_draw,
    (void (*)(void))mc_exit_delay_enter,
    (void (*)(void))menu_screen_noop,
    0,
};
#if GT_LOCALE_JP
static struct {
    unsigned char slot_flag;
    unsigned char tpage;
    unsigned char tile_coord_bytes[6];
    unsigned int wh;
    unsigned int uv;
} s_frontend_tile_icons_jp[12] = {
    { 1, 23, { 0, 0, 0, 0, 0, 0 }, 0x00500050u, 0x7c1c0000u },
    { 1, 23, { 80, 0, 0, 0, 0, 0 }, 0x00500050u, 0x7c1c0050u },
    { 1, 23, { 160, 0, 0, 0, 0, 0 }, 0x00500050u, 0x7c1c00a0u },
    { 1, 23, { 0, 0, 80, 0, 0, 0 }, 0x00500050u, 0x7c1c5000u },
    { 1, 23, { 80, 0, 80, 0, 0, 0 }, 0x00500050u, 0x7c1c5050u },
    { 1, 23, { 160, 0, 80, 0, 0, 0 }, 0x00500050u, 0x7c1c50a0u },
    { 1, 23, { 0, 0, 160, 0, 0, 0 }, 0x00500050u, 0x7c1ca000u },
    { 1, 23, { 80, 0, 160, 0, 0, 0 }, 0x00500050u, 0x7c1ca050u },
    { 1, 23, { 160, 0, 160, 0, 0, 0 }, 0x00500050u, 0x7c1ca0a0u },
    { 1, 24, { 0, 0, 0, 0, 0, 0 }, 0x00500050u, 0x7c1c0000u },
    { 1, 24, { 80, 0, 0, 0, 0, 0 }, 0x00500050u, 0x7c1c0050u },
    { 1, 24, { 160, 0, 0, 0, 0, 0 }, 0x00500050u, 0x7c1c00a0u },
};
#endif
