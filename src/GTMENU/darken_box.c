/* Darkens a box: a grey semi-transparent quad drawn in subtractive mode. */
void *draw_filled_rect(unsigned int *ot, unsigned int *rect, unsigned int color);
void *emit_tpage_prim(unsigned int *ot, unsigned short tpage);

int darken_box(int ot, int box, int level)
{
    level &= 0xff;
    draw_filled_rect(ot, box, level | level << 8 | level << 16 | 0x2000000);
    return emit_tpage_prim(ot, 0x40);
}
