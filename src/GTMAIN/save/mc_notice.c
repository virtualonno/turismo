#include "gt_config.h"
#include "font/kanji_glyph_cache.h"
#include "memcard/mc_screen_state.h"
#if GT_LOCALE_WEST
void mc_set_text_style_west(int);
#endif

void mc_draw_notice(MC_DRAW_NOTICE_PARAMS)
{
    int offset;

#if GT_LOCALE_WEST
    mc_set_text_style_west(fade);
#endif
    offset = (kanji_string_width((int)text) >> 1) - 160;
    draw_kanji_string((int)ot, x - offset, y + 114, text);
}

void mc_draw_two_line_notice(MC_DRAW_TWO_LINE_NOTICE_PARAMS)
{
    int firstOffset;
    int secondOffset;

#if GT_LOCALE_WEST
    mc_set_text_style_west(fade);
#endif
    firstOffset = (kanji_string_width((int)first) >> 1) - 160;
    draw_kanji_string(ot, x - firstOffset, y + 114, first);
    secondOffset = (kanji_string_width((int)second) >> 1) - 160;
    draw_kanji_string(ot, x - secondOffset, y + 130, second);
}
