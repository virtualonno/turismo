void font_draw_char(int);
void font_set_pos(int, int);
int font_set_ot(int ot);

void font_draw_mono_string(int ot, int x, int y, char *s)
{
    int c;

    font_set_ot(ot);
    font_set_pos(x, y);
    while ((c = *s) != 0) {
        s++;
        font_draw_char(c);
    }
}
