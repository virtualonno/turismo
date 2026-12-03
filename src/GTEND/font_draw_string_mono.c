/* Keep int parameter here: unsigned char adds an andi 0xff at the call site. */
int font_putc_mono(int ch);
void font_set_pos(int, int);
void font_begin_ot(void *ot);

static void font_draw_string_mono(void *ot, int x, int y, char *s)
{
    int c;

    font_begin_ot(ot);
    font_set_pos(x, y);
    while ((c = *s) != 0) {
        s++;
        font_putc_mono(c);
    }
}
