#if defined(VERSION_US) || defined(VERSION_EU)
int pack_gray_rgb();
void bmp_font_select();
void font_set_code();
void bmp_font_set_color();

void mc_dialog_set_font(int brightness)
{
    int color;

    bmp_font_select(2);
    font_set_code(2);
    color = pack_gray_rgb(brightness >> 1);
    bmp_font_set_color(color);
}
#endif
