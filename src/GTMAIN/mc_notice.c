#if defined(VERSION_US) || defined(VERSION_EU)
void mc_set_text_style_west(int);
int kanji_string_width(int text);
void draw_kanji_string(int ot, int x, int y, unsigned char *str);
#else
extern void draw_kanji_string(int ot, int x, int y, unsigned char *str);
int kanji_string_width(int str);
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
void mc_draw_centered_notice(void *ot, int x, int y, unsigned char *text, int text_style)
{
    int offset;

    mc_set_text_style_west(text_style);
    offset = (kanji_string_width((int)text) >> 1) - 160;
    draw_kanji_string((int)ot, x - offset, y + 114, (int)text);
}
#else
void mc_draw_centered_notice(void *ot, int x, int y, unsigned char *text)
{
    int offset;

    offset = (kanji_string_width((int)text) >> 1) - 160;
    draw_kanji_string((int)ot, x - offset, y + 114, text);
}
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl\tmc_dialog_draw_line\nmc_dialog_draw_line = mc_draw_centered_notice\n");
#endif
#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl\tmc_draw_notice\nmc_draw_notice = mc_draw_centered_notice\n");
#endif

extern int kanji_string_width(int str);
#if defined(VERSION_US) || defined(VERSION_EU)
extern void mc_set_text_style_west(int);
#endif

void mc_draw_two_line_notice(void *ot, int x, int y, unsigned char *first, unsigned char *second
#if defined(VERSION_US) || defined(VERSION_EU)
                   , int color
#endif
)
{
    int firstOffset;
    int secondOffset;

#if defined(VERSION_US) || defined(VERSION_EU)
    mc_set_text_style_west(color);
#endif
    firstOffset = (kanji_string_width((int)first) >> 1) - 160;
    draw_kanji_string(ot, x - firstOffset, y + 114, first);
    secondOffset = (kanji_string_width((int)second) >> 1) - 160;
    draw_kanji_string(ot, x - secondOffset, y + 130, second);
}
#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl\tmc_dialog_draw_two_lines_us\nmc_dialog_draw_two_lines_us = mc_draw_two_line_notice\n");
#endif
