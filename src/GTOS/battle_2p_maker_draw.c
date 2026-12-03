#include "texture_sprite.h"
#include "menu_pulse.h"

#if defined(VERSION_US) || defined(VERSION_EU)
#include "scroll_menu.h"

extern TextureSprite g_gtos_arcade_maker_sprites_us[12];
extern unsigned char g_gtos_us_selected_language;
int menu_pulse_channel(int, int);
void scroll_menu_draw(int ot, struct ScrollMenu *m, int x, int y, int state, int bright, int record_layout, ScrollMenuLayout *layout);
void draw_sprite_scaled(TextureSprite *sprite, char *ot, int x, int y, int shade_in, int scale);

void battle_2p_maker_draw(struct ScrollMenu *menu, int ot, int x, int y, int state, int brightness)
{
    ScrollMenuLayout layout;
    int i;
    int idx;

    scroll_menu_draw(ot, menu, x, y, state, brightness, 1, &layout);
    if (g_gtos_us_selected_language == 0) {
        i = 0;
        idx = layout.idx[0];
        while (idx >= 0) {
            if (idx == 1) {
                int scale = menu->items[1].param;
                int left = (g_gtos_arcade_maker_sprites_us[0].w * scale) >> 7;
                int right = (g_gtos_arcade_maker_sprites_us[11].w * scale) >> 7;
                int alpha = layout.alpha[i];

                if (menu->selected == 1)
                    alpha = menu_pulse_channel(PULSE_CH_R, alpha);
                draw_sprite_scaled(&g_gtos_arcade_maker_sprites_us[0], (char *)(ot + 4), layout.x[i] - ((left + right) >> 1), layout.y[i], alpha,
                              menu->items[1].param);
                draw_sprite_scaled(&g_gtos_arcade_maker_sprites_us[11], (char *)(ot + 4), layout.x[i] - ((right - left) >> 1), layout.y[i], alpha,
                              menu->items[1].param);
            }
            idx = layout.idx[++i];
        }
    }
}
#endif
