void *add_sprt(unsigned int *ot, unsigned int xy0, unsigned int uv0, unsigned int wh, unsigned int rgb0);
void *add_draw_mode(unsigned int *ot, unsigned short mode);

void draw_menu_background(int ot, int x, int y, int r, unsigned char g, unsigned char b)
{
    int c = (r & 0xff) | (g << 8) | (b << 16) | 0x01000000;
    add_sprt(ot, (x & 0xffff) | (y << 16), 0x3ff00000, 0x00f00100, c);
    add_draw_mode(ot, 684);
    add_sprt(ot, ((x + 256) & 0xffff) | (y << 16), 0x3ff00000, 0x00f00040, c);
    add_draw_mode(ot, 686);
}
