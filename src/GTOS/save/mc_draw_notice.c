#include "font/kanji_glyph_cache.h"
#include "memcard/mc_screen_state.h"

void mc_draw_notice(MC_DRAW_NOTICE_PARAMS)
{
    int offset;

    offset = (kanji_string_width((int)text) >> 1) - 160;
    draw_kanji_string(ot, x - offset, y + 114, text);
}

void mc_draw_two_line_notice(MC_DRAW_TWO_LINE_NOTICE_PARAMS)
{
    int firstOffset;
    int secondOffset;

    firstOffset = (kanji_string_width((int)first) >> 1) - 160;
    draw_kanji_string(ot, x - firstOffset, y + 114, first);
    secondOffset = (kanji_string_width((int)second) >> 1) - 160;
    draw_kanji_string(ot, x - secondOffset, y + 130, second);
}
