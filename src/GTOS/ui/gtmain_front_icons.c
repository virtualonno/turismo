/* Frontend menu scroll state and shared menu icon sprites. */
#include "gt_config.h"
#include "gt_ui_manifests.h"
#include "graphics/texture_sprite.h"
#include "ui/scroll_menu.h"
#include "../../GTMAIN/tune_setting.h"

static struct ScrollMenu frontend_scroll_state = { 1, 0, 4, 16, 0, 1, 16, 18, 1, 0, 0, 0 };
struct FrontendGridState {
    unsigned char count;
    unsigned char selected;
    short height;
    short step;
    short flags;
    void *items;
    unsigned char state;
    unsigned char initial_selection;
} frontend_grid_state = { 8, 0, 210, 16, 0, 0, 0, 0 };

IconInfo k_gtos_frontend_icon_table[17] = {
    { 1, 8, { 0, 0, 24, 0, 0, 0 }, 0x00100070u, 0x00000000u },
    { 1, 8, { 0, 0, 88, 0, 0, 0 }, 0x00100070u, 0x00000000u },
    { 1, 8, { 112, 0, 88, 0, 0, 0 }, 0x00100090u, 0x00000000u },
    { 1, 8, { 112, 0, 104, 0, 0, 0 }, 0x00100090u, 0x00000000u },
    GTOS_FRONTEND_ICON_MID_INIT,
    { 0, 8, { 72, 0, 40, 0, 0, 0 }, 0x00100078u, 0x00000000u },
    { 0, 8, { 192, 0, 40, 0, 0, 0 }, 0x00100008u, 0x00000000u },
    { 0, 8, { 200, 0, 40, 0, 0, 0 }, 0x00100008u, 0x00000000u },
    { 0, 8, { 208, 0, 40, 0, 0, 0 }, 0x00080018u, 0x00000000u },
    { 0, 8, { 208, 0, 48, 0, 0, 0 }, 0x00080018u, 0x00000000u },
    { 0, 8, { 0, 0, 56, 0, 0, 0 }, 0x00100020u, 0x00000000u },
    { 0, 8, { 32, 0, 56, 0, 0, 0 }, 0x00100020u, 0x00000000u },
    { 0, 8, { 0, 0, 72, 0, 0, 0 }, 0x00100020u, 0x00000000u },
    { 0, 8, { 32, 0, 72, 0, 0, 0 }, 0x00100020u, 0x00000000u },
    { 0, 8, { 64, 0, 56, 0, 0, 0 }, 0x00100020u, 0x00000000u },
};

struct TuneSpriteEntry g_gtmain_tuning_digit_and_cursor_sprites[11] = {
    { 0x00500801, 0x00000000, 0x00180010, 0x00000000 },
    { 0x00600800, 0x00000000, 0x00180010, 0x00000000 },
    { 0x00700800, 0x00000000, 0x00180010, 0x00000000 },
    { 0x00800800, 0x00000000, 0x00180010, 0x00000000 },
    { 0x00900800, 0x00000000, 0x00180010, 0x00000000 },
    { 0x00a00800, 0x00000000, 0x00180010, 0x00000000 },
    { 0x00b00800, 0x00000000, 0x00180010, 0x00000000 },
    { 0x00c00800, 0x00000000, 0x00180010, 0x00000000 },
    { 0x00d00800, 0x00000000, 0x00180010, 0x00000000 },
    { 0x00e00800, 0x00000000, 0x00180010, 0x00000000 },
    { 0x00f00800, 0x00000000, 0x00180010, 0x00000000 },
};

PitSprite g_gtos_tune_tab_icon_sprs[10] = {
    { 1, 8, 96, 56, { 0, 0 }, 32, 32, 0 },
    { 1, 8, 96, 56, { 0, 0 }, 32, 32, 0 },
    { 1, 8, 128, 56, { 0, 0 }, 32, 32, 0 },
    { 1, 8, 128, 56, { 0, 0 }, 32, 32, 0 },
    { 1, 8, 160, 56, { 0, 0 }, 32, 32, 0 },
    { 1, 8, 160, 56, { 0, 0 }, 32, 32, 0 },
    { 1, 8, 192, 56, { 0, 0 }, 32, 32, 0 },
    { 1, 8, 192, 56, { 0, 0 }, 32, 32, 0 },
    { 1, 8, 224, 56, { 0, 0 }, 32, 32, 0 },
    { 1, 8, 224, 56, { 0, 0 }, 32, 32, 0 },
};

asm("\t.globl g_gtos_frontend_scroll_state\n"
    "g_gtos_frontend_scroll_state = frontend_scroll_state\n"
    "\t.globl g_gtmain_frontend_icon_sprites\n"
    "g_gtmain_frontend_icon_sprites = k_gtos_frontend_icon_table\n");
