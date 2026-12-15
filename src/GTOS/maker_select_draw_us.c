#include "gt_config.h"
#include "gtos_internal.h"
#include "scroll_menu.h"
#include "texture_sprite.h"
#include "menu_pulse.h"
/* Maker select screen, Western builds: draw handler for the maker menu. */

int menu_pulse_channel(int channel, int scale);
void draw_sprite(TextureSprite *sprite, unsigned int *ot, int x, int y, int shade);
void scroll_menu_draw(int ot, struct ScrollMenu *m, int x, int y, int state, int bright, int record_layout, ScrollMenuLayout *layout);

#if GT_LOCALE_WEST
#if GT_LOCALE_US
extern TextureSprite g_gtos_arcade_maker_sprites_us[12];
#define MAKER_SCROLL_MENU g_gtos_maker_scroll_menu_us
#define MAKER_SPRITES     g_gtos_arcade_maker_sprites_us
#define MAKER_LANG        g_gtos_us_selected_language
#else
extern struct ScrollMenu g_gtos_maker_scroll_menu_eu;
extern TextureSprite g_gtos_arcade_maker_sprites_eu[];
#define MAKER_SCROLL_MENU g_gtos_maker_scroll_menu_eu
#define MAKER_SPRITES     g_gtos_arcade_maker_sprites_eu
#define MAKER_LANG        g_gtos_eu_selected_language
#endif

int maker_select_draw(int ot, int x, int y, int state, int brightness)
{
    ScrollMenuLayout layout;
    int i;
    int idx;

    scroll_menu_draw(ot, &MAKER_SCROLL_MENU, x + 160, y + 60, state, brightness, 1, &layout);
    if (MAKER_LANG == 0) {
        i = 0;
        idx = layout.idx[0];
        while (idx >= 0) {
            if (idx == 1) {
                int shade = layout.alpha[i];
                int left = MAKER_SPRITES[0].w;
                int right = MAKER_SPRITES[11].w;

                if (MAKER_SCROLL_MENU.selected == 1)
                    shade = menu_pulse_channel(PULSE_CH_R, shade);
                draw_sprite(&MAKER_SPRITES[0], (unsigned int *)(ot + 4), layout.x[i] - ((left + right) >> 1), layout.y[i], shade);
                draw_sprite(&MAKER_SPRITES[11], (unsigned int *)(ot + 4), layout.x[i] - ((right - left) >> 1), layout.y[i], shade);
            }
            idx = layout.idx[++i];
        }
    }
    return 0;
}
#endif
