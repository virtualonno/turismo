#include "gt_config.h"
#if GT_LOCALE_WEST
void mc_set_text_style_west(int);
int kanji_string_width(unsigned char *text);
void draw_kanji_string(void *ot, int x, int y, unsigned char *str);
#else
extern void draw_kanji_string(void *ot, int x, int y, unsigned char *str);
int kanji_string_width(unsigned char *str);
#endif

#if GT_LOCALE_WEST
void mc_draw_notice(void *ot, int x, int y, unsigned char *text, int text_style)
#else
void mc_draw_notice(void *ot, int x, int y, unsigned char *text)
#endif
{
    int offset;

#if GT_LOCALE_WEST
    mc_set_text_style_west(text_style);
#endif
    offset = (kanji_string_width((int)text) >> 1) - 160;
    draw_kanji_string((int)ot, x - offset, y + 114, text);
}

extern int kanji_string_width(unsigned char *str);
#if GT_LOCALE_WEST
extern void mc_set_text_style_west(int);
#endif

#if GT_LOCALE_WEST
void mc_draw_two_line_notice(void *ot, int x, int y, unsigned char *first, unsigned char *second, int color)
#else
void mc_draw_two_line_notice(void *ot, int x, int y, unsigned char *first, unsigned char *second)
#endif
{
    int firstOffset;
    int secondOffset;

#if GT_LOCALE_WEST
    mc_set_text_style_west(color);
#endif
    firstOffset = (kanji_string_width((int)first) >> 1) - 160;
    draw_kanji_string(ot, x - firstOffset, y + 114, first);
    secondOffset = (kanji_string_width((int)second) >> 1) - 160;
    draw_kanji_string(ot, x - secondOffset, y + 130, second);
}
