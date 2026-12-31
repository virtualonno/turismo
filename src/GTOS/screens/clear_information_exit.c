#include "ui/gt_screen_descriptor.h"
#include "gt_config.h"
#include "gt_ui_manifests.h"
#include "clear_information.h"

#include "graphics/texture_sprite.h"
#include "../gtos_internal.h"
#include "screens/screens_decls.h"
#include "../gtos_data_externs.h"


static int clear_information_exit(void)
{
    arcade_xa_start();
    return -1;
}

struct GTScreenDescriptor k_gtos_clear_info_screen_desc = {
    0x200,
    (char *)g_opt_title_str,
    clear_information_update,
    clear_information_draw,
    clear_information_enter,
    clear_information_exit,
    0x11,
};

char g_gtos_analog_calib_axis_mode = 3;

TextureSprite k_gtos_ctrl_button_sprites[33] = GTOS_CTRL_BUTTON_SPRITES_INIT;

TextureSprite k_gtos_analog_gauge_cursor_sprite = GTOS_ANALOG_GAUGE_CURSOR_SPRITE_INIT;
