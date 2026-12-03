void *add_sprite_prim(unsigned int *ot, unsigned int xy0, unsigned int uv0, unsigned int wh, unsigned int rgb0);
void *add_tpage_prim(unsigned int *ot, unsigned short tpage);

void draw_full_screen_image(int ot, int x, int y, unsigned char red, unsigned char green, unsigned char blue)
{
    int x0 = (x & 0xffff) | (y << 16);
    int col = red | (green << 8) | (blue << 16) | 0x01000000;
    add_sprite_prim(ot, x0, 0x7fd80000, 0x00f00100, col);
    add_tpage_prim(ot, 695);
    add_sprite_prim(ot, ((x + 256) & 0xffff) | (y << 16), 0x7fd80000, 0x00f00040, col);
    add_tpage_prim(ot, 697);
}
