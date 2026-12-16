#include "draw_menu_background.h"
void *add_sprite_prim(void *ot, unsigned int xy0, unsigned int uv0, unsigned int wh, unsigned int rgb0);
void *add_tpage_prim(void *ot, unsigned short mode);

void draw_menu_background(int ot, int x, int y, int r, int g, int b)
{
    int c = (r & 0xff) | ((g & 0xff) << 8) | ((b & 0xff) << 16) | 0x01000000;
    add_sprite_prim(ot, (x & 0xffff) | (y << 16), 0x3ff00000, 0x00f00100, c);
    add_tpage_prim(ot, 684);
    add_sprite_prim(ot, ((x + 256) & 0xffff) | (y << 16), 0x3ff00000, 0x00f00040, c);
    add_tpage_prim(ot, 686);
}
