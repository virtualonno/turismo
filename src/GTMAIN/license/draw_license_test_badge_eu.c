#include "gt_config.h"
#include "font/font_glyph.h"
#include "license_icon.h"
#include "ui/ui_decls.h"
#include "graphics/ordering_table.h"
#if GT_LOCALE_EU
#include "graphics/screen_rect.h"
#include "../race_font.h"
extern unsigned char *license_group_ranks(void);
struct TextureSprite;
extern void draw_sprite(struct TextureSprite *, unsigned int *, int, int, int);

void draw_license_test_badge_eu(void *draw, int x, int y, int style, int index)
{
    char text[8];
    ScreenRect bounds;
    int shade;
    int icon;
    Icon *icons;

    text[0] = 0;
    text[1] = 0;
    icon = license_group_ranks()[index];
    icons = k_gtmain_license_tier_icons;
    draw_sprite(&icons[icon], draw, x - 8, y + 10, style);
    {
        short left = x - 9, top = y + 9, right = x + 8, bottom = y + 26;
        ScreenRect rect = { left, top, right, bottom };
        bounds = rect;
    }
    shade = (style >> 2) & 0xff;
    draw_rect_outline(draw, &bounds, shade | (shade << 8) | (shade << 16));
    font_set_tint(menu_gray_color(style >> 1));
    font_set_face(RACE_FONT_8);
    font_set_mode(0);
    text[0] = index + '1';
    font_print_string((int)draw, x - (font_string_width(FONT_FACE_12, text) >> 1), y, (int)text);
}
#endif
