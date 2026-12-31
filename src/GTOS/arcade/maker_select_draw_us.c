#include "gt_config.h"
#include "../gtos_internal.h"
#include "ui/scroll_menu.h"
#include "graphics/texture_sprite.h"
#include "ui/ui_decls.h"
/* Maker select screen, Western builds: draw handler for the maker menu. */


#if GT_LOCALE_WEST
#if GT_LOCALE_US
#define MAKER_LANG        g_gtos_us_selected_language
#else
#define MAKER_LANG        g_gtos_eu_selected_language
#endif

int maker_select_draw(int ot, int x, int y, int state, int brightness)
{
    ScrollMenuLayout layout;
    int i;
    int idx;

    scroll_menu_draw(ot, (struct ScrollMenu *)&g_gtos_maker_scroll_menu_jp, x + 160, y + 60, state, brightness, 1, &layout);
    if (MAKER_LANG == 0) {
        i = 0;
        idx = layout.idx[0];
        while (idx >= 0) {
            if (idx == 1) {
                int shade = layout.alpha[i];
                int left = g_gtos_arcade_maker_logo_sprites[1].w;
                int right = g_gtos_arcade_maker_logo_sprites[12].w;

                if (((struct ScrollMenu *)&g_gtos_maker_scroll_menu_jp)->selected == 1)
                    shade = menu_pulse_channel(PULSE_CH_R, shade);
                draw_sprite(&g_gtos_arcade_maker_logo_sprites[1], (unsigned int *)(ot + 4), layout.x[i] - ((left + right) >> 1), layout.y[i], shade);
                draw_sprite(&g_gtos_arcade_maker_logo_sprites[12], (unsigned int *)(ot + 4), layout.x[i] - ((right - left) >> 1), layout.y[i], shade);
            }
            idx = layout.idx[++i];
        }
    }
    return 0;
}
#endif
