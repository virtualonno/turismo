#include "gt_config.h"
#if GT_LOCALE_EU
#include "screen_rect.h"
#include "race_font.h"
#include "license_icon.h"
extern Icon k_gtmain_license_tier_icons[];
extern unsigned char *license_group_ranks(void);
struct TextureSprite;
extern void draw_sprite(struct TextureSprite *, unsigned int *, int, int, int);
extern void *draw_rect_outline(void *, const void *, unsigned int);
extern int menu_gray_color(int);
extern void font_set_tint(unsigned int);
extern void font_set_face(int);
extern void font_set_mode(int);
extern int font_string_width(int, char *);
extern void font_print_string(void *, int, int, const char *);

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
    font_print_string((int)draw, x - (font_string_width(2, text) >> 1), y, (int)text);
}
#endif
