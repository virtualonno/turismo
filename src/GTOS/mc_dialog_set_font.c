#if defined(VERSION_US) || defined(VERSION_EU)
int menu_gray_color(int gray);
void font_set_face(int font);
void font_set_mode(int code);
void font_set_tint(unsigned int rgb);

void mc_dialog_set_font(int brightness)
{
    int color;

    font_set_face(2);
    font_set_mode(2);
    color = menu_gray_color(brightness >> 1);
    font_set_tint(color);
}
#endif
