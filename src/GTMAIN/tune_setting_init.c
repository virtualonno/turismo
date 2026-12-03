#include "tune_setting.h"
#include "gtmain_internal.h"
/* Tune setting screen entry: resets the setting adjuster. */


int tune_setting_init(void)
{
    setting_slider_reset((struct SettingSliderList *)&g_gtmain_active_slider_menu);
    return 0;
}

/* Tune file screen: the tune screens' part sprites, each at its own place. */
static TuneDiagramPartRow tune_part_sprites[17] = {
    { 8, 158, 4, 0 },
    { 56, 158, 6, 0 },
    { 128, 158, 8, 0 },
    { 240, 150, 10, 0 },
    { 8, 150, 24, 0 },
    { 72, 150, 25, 0 },
    { 76, 48, 12, 0 },
    { 192, 48, 13, 0 },
    { 8, 174, 14, 0 },
    { 56, 142, 15, 0 },
    { 104, 174, 16, 0 },
    { 264, 142, 17, 0 },
    { 56, 48, 1, 0 },
    { 8, 142, 2, 0 },
    { 56, 142, 3, 0 },
    { 104, 142, 0, 0 },
    { -1, -1, -1, -1 },
};
void menu_bgm_poll(void);
void tune_diagram_sprite_draw(int, int, int, int, int);
void add_tpage_prim(int, int);

void tune_part_sprites_draw(int ot, int x, int y, int shade)
{
    TuneDiagramPartRow *p = tune_part_sprites;
    int level;
    int color;
    menu_bgm_poll();
    level = (shade >> 3) & 0xff;
    color = level | (level << 8) | (level << 16) | 0x03000000;
    while (p->mode >= 0) {
        tune_diagram_sprite_draw(ot, x + p->x, y + p->y, p->spr, color);
        p++;
    }
    add_tpage_prim(ot, 569);
}
