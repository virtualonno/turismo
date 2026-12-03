#include "scroll_menu.h"
#include "texture_sprite.h"
#include "menu_pulse.h"
/* Maker select screen, North American build: draw handler for the maker menu. */

#ifdef VERSION_US
extern TextureSprite g_gtos_arcade_maker_sprites_us[12];
extern struct ScrollMenu g_gtos_maker_scroll_menu_us;
extern unsigned char g_gtos_us_selected_language;
int menu_pulse_channel(int, int);
void draw_sprite();
void scroll_menu_draw(int, void *, int, int, int, int, int, int);

int maker_select_draw(int ot, int x, int y, int state, int brightness)
{
    ScrollMenuLayout layout;
    int i;
    int idx;

    scroll_menu_draw(ot, &g_gtos_maker_scroll_menu_us, x + 160, y + 60, state, brightness, 1, (int)&layout);
    if (g_gtos_us_selected_language == 0) {
        i = 0;
        idx = layout.idx[0];
        while (idx >= 0) {
            if (idx == 1) {
                int shade = layout.alpha[i];
                int left = g_gtos_arcade_maker_sprites_us[0].w;
                int right = g_gtos_arcade_maker_sprites_us[11].w;

                if (g_gtos_maker_scroll_menu_us.selected == 1)
                    shade = menu_pulse_channel(PULSE_CH_R, shade);
                draw_sprite(&g_gtos_arcade_maker_sprites_us[0], ot + 4, layout.x[i] - ((left + right) >> 1), layout.y[i], shade);
                draw_sprite(&g_gtos_arcade_maker_sprites_us[11], ot + 4, layout.x[i] - ((right - left) >> 1), layout.y[i], shade);
            }
            idx = layout.idx[++i];
        }
    }
    return 0;
}

#endif

/* Maker select screen, European build: draw handler for the maker menu. */
#ifdef VERSION_EU
#include "scroll_menu.h"
#include "texture_sprite.h"

extern struct ScrollMenu g_gtos_maker_scroll_menu_eu;
extern TextureSprite g_gtos_arcade_maker_sprites_eu[];
extern unsigned char g_gtos_eu_selected_language;
int menu_pulse_channel(int, int);
void draw_sprite();
void scroll_menu_draw(int, void *, int, int, int, int, int, int);

int maker_select_draw(int ot, int x, int y, int state, int brightness)
{
    ScrollMenuLayout layout;
    int i, idx;

    scroll_menu_draw(ot, &g_gtos_maker_scroll_menu_eu, x + 160, y + 60, state, brightness, 1, (int)&layout);
    if (g_gtos_eu_selected_language == 0) {
        for (i = 0; (idx = layout.idx[i]) >= 0; i++) {
            if (idx == 1) {
                int shade = layout.alpha[i];
                int left = g_gtos_arcade_maker_sprites_eu[0].w;
                int right = g_gtos_arcade_maker_sprites_eu[11].w;

                if (g_gtos_maker_scroll_menu_eu.selected == idx)
                    shade = menu_pulse_channel(PULSE_CH_R, shade);
                draw_sprite(&g_gtos_arcade_maker_sprites_eu[0], ot + 4, layout.x[i] - ((left + right) >> 1), layout.y[i], shade);
                draw_sprite(&g_gtos_arcade_maker_sprites_eu[11], ot + 4, layout.x[i] - ((right - left) >> 1), layout.y[i], shade);
            }
        }
    }
    return 0;
}
#endif
