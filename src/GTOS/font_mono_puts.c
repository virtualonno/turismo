/* Keep int parameter here: unsigned char adds an andi 0xff at the call site. */
int font_mono_putc(int ch);
void font_set_pos(int, int);
void font_set_ot(int);

static void font_mono_puts(int ot, int x, int y, char *s)
{
    int c;

    font_set_ot(ot);
    font_set_pos(x, y);
    while ((c = *s) != 0) {
        s++;
        font_mono_putc(c);
    }
}
